# Changelog

Format: [Keep a Changelog](https://keepachangelog.com/); versions: SemVer.
Versions up to 1.1.2 were released in
[gps-mgrs-toolkit](https://github.com/ColdBore-RD/gps-mgrs-toolkit/blob/main/CHANGELOG.md).

## [1.2.0] - 2026-12-22
First release as a standalone library. The conversion math is unchanged from 1.1.2.
### Added
- Compile-time check for a 64-bit `double` and 32-bit `int`. Classic AVR boards used to compile and return wrong results; the build now stops with an explanation.
- Examples: `BasicConversion`, `GPSToMGRS` (TinyGPSPlus, with a fix-age check) and `Validation`.
- `keywords.txt` for syntax highlighting.
- `tests/geographiclib`: compares the library with GeographicLib on random points.
### Changed
- `library.properties` lists the supported architectures instead of `*`.
- The easting and northing digits are written without `sprintf`, which removes two false buffer-overflow warnings from GCC. The output is the same.
