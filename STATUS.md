# STATUS

**Status:** active (1.2.0 released and in Library Manager)
**Category:** electronics
**Next step:** none planned; fix issues as they are reported
**Updated:** 2026-12-22

## Handoff notes
- Extracted from gps-mgrs-toolkit 1.1.2. The conversion math is unchanged; new here are the compile-time type check, the examples and the packaging.
- Tested 2026-12-22 in a Debian VM: host test (GCC and Clang, C++11 to C++20, sanitizers, emulated ARM, RISC-V and big-endian MIPS), 15.5 million points against GeographicLib, examples compiled on 13 non-AVR cores, `Validation` run on emulated ESP32 and ESP32-C3. AVR builds stop as intended.
- `Validation` passed 10 of 10 on a physical XIAO ESP32-S3, 2026-12-22 (two runs).
- In Library Manager since 2026-12-22 (arduino/library-registry#9961). New version tags are picked up automatically.
- gps-mgrs-toolkit uses this library since 2026-12-22 and no longer has its own copy.

## Open threads
- https://docs.arduino.cc/libraries/mgrs/ gave a 404 on 2026-12-22; check that it appears.
- `arduino-lint` is not installed on the laptop (1.2.0 was linted in a VM, `submit` mode). The `update` mode in `CLAUDE.md` has not been run yet: lint before the next tag.
