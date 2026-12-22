# STATUS

**Status:** active (1.2.0 released)
**Category:** electronics
**Next step:** get the library into the Arduino Library Manager (pull request to arduino/library-registry)
**Updated:** 2026-12-22

## Handoff notes
- Extracted from gps-mgrs-toolkit 1.1.2. The conversion math is unchanged; new here are the compile-time type check, the examples and the packaging.
- Tested 2026-12-22 in a Debian VM: host test (GCC and Clang, C++11 to C++20, sanitizers, emulated ARM, RISC-V and big-endian MIPS), 15.5 million points against GeographicLib, examples compiled on 13 non-AVR cores, `Validation` run on emulated ESP32 and ESP32-C3. AVR builds stop as intended.
- `Validation` passed 10 of 10 on a physical XIAO ESP32-S3, 2026-12-22 (two runs).
- Next in gps-mgrs-toolkit: use this library and drop its copy.
- Once listed: add the Library Manager install step to the README.
