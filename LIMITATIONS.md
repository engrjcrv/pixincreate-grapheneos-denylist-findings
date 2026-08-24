# Limitations

- This contribution is based on one Pixel 8 / GrapheneOS / Android 17 SDK 37 device.
- This does not claim to fix Shamiko.
- Shamiko's internal certificate/identity decision path was not proven.
- The exact internal reason Shamiko requests only `DLCLOSE_MODULE_LIBRARY` remains unknown.
- The generalized module is an experimental proof-of-concept compatibility module, not an official Pixincreate solution.
- RootBeerFresh did not become fully green; one separate SELinux-related check remained red.
- The old RootBeerFresh-only control module is legacy diagnostic-only and should not be confused with the general module.
- The MagiskBoot compression change should be reviewed as a reconstruction packaging mismatch, not assumed to be an upstream bug.
- No broad cross-device or cross-version compatibility testing was performed.
- No upload/submission is included in this bundle.
