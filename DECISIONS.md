# DECISIONS

Newest first.

## 2026-12-22 - Standalone library instead of a TinyGPSPlus pull request
Options considered: a pull request to TinyGPSPlus, a standalone library. Chosen: standalone. Why: TinyGPSPlus parses NMEA and has many open pull requests with no push since May 2024; the converter works with any position source; the Library Manager index had no MGRS library. Consequence: Library Manager needs `library.properties` at the repo root, so the library gets its own repo. This repo becomes the canonical copy once published; until then gps-mgrs-toolkit 1.1.2 is.

## 2026-12-22 - Stop the build on boards with a 32-bit double
Options considered: document the limit, warn, stop the build. Chosen: `static_assert` in both public headers. Why: a wrong grid reference that looks right is worse than no build.
