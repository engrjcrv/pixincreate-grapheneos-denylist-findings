#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUT="$ROOT/out"
MOD="$ROOT/module"
SRC="$ROOT/src/nbv3_general.cpp"

rm -rf "$OUT"
mkdir -p "$OUT/zip/zygisk" "$MOD/zygisk"

CXX="${CXX:-}"
if [[ -z "$CXX" ]]; then
  for c in \
    "${ANDROID_NDK_HOME:-}/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android35-clang++" \
    "${ANDROID_NDK_ROOT:-}/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android35-clang++" \
    "aarch64-linux-android35-clang++" \
    "aarch64-linux-android35-clang++" \
    aarch64-linux-android35-clang++ \
    aarch64-linux-android34-clang++ \
    aarch64-linux-android30-clang++; do
    if command -v "$c" >/dev/null 2>&1; then
      CXX="$c"
      break
    fi
  done
fi

if [[ -z "$CXX" ]]; then
  echo "No Android AArch64 clang++ found" >&2
  exit 1
fi

"$CXX" -std=c++20 -fPIC -shared -Oz -fvisibility=hidden -fno-exceptions -fno-rtti \
  -nostdlib++ -Wall -Wextra -Werror -I"$ROOT/src" "$SRC" -llog \
  -Wl,--as-needed -Wl,--strip-all \
  -o "$MOD/zygisk/arm64-v8a.so"

cp "$MOD/module.prop" "$OUT/zip/module.prop"
cp "$MOD/customize.sh" "$OUT/zip/customize.sh"
cp "$MOD/zygisk/arm64-v8a.so" "$OUT/zip/zygisk/arm64-v8a.so"

(cd "$OUT/zip" && zip -qry "$OUT/nbv3-compat-general.zip" .)
sha256sum "$MOD/zygisk/arm64-v8a.so" "$OUT/nbv3-compat-general.zip" > "$OUT/SHA256SUMS"

echo "CXX=$CXX" > "$OUT/BUILD-INFO.txt"
cat "$OUT/SHA256SUMS" >> "$OUT/BUILD-INFO.txt"
