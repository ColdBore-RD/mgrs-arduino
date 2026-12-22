# mgrs-arduino

Standalone Arduino library `MGRS`: WGS84 latitude/longitude to UTM and MGRS. MIT. Laid out for the
Arduino Library Manager, so `library.properties` stays at the repo root.

## Layout
- `src\`: `MGRS.*` (lettering, string), `UTM.*` (projection, zones), `GeoConstants.h` (WGS84).
- `examples\`: one folder per sketch.
- `tests\host\`: PC regression test. `tests\geographiclib\`: random comparison with GeographicLib. `tests\compile\`: builds the examples for ESP32.

## Test and build
```powershell
g++ -std=c++11 -Wall -Wextra -Itests/host/shim -Isrc tests/host/host_test.cpp src/MGRS.cpp src/UTM.cpp -o host_test.exe; .\host_test.exe
powershell -File tests\compile\compile.ps1
arduino-lint --library-manager submit (Get-Location).Path   # "update" once the library is listed
```

## Rules
- No `sketch.yaml` in `examples\`: arduino-lint 1.3.0 crashes on `dir:` library entries, and Library Manager runs that linter. `compile.ps1` creates the profile in a temporary copy.
- Run the host test after any change in `src\`; every reference string must still match.
- Keep the `static_assert` in both public headers: AVR would compile and give wrong grids.
- `name=MGRS` can't change once the library is listed.
- Release: bump `version` in `library.properties`, update `CHANGELOG.md`, then tag `vX.Y.Z`. Library Manager reads tags, so lint before tagging.
- No symlinks, `.exe` files or `.development` file in the repo: Library Manager rejects them.
- Public content: no real positions, hostnames or credentials.
