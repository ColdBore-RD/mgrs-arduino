# mgrs-arduino

`MGRS` is an Arduino library that converts a WGS84 latitude and longitude to a
[Military Grid Reference System](https://en.wikipedia.org/wiki/Military_Grid_Reference_System)
(MGRS) string, such as `18SUJ2339407395`, or to raw UTM coordinates. It has no dependencies and
takes positions from any source, including GPS parsers such as
[TinyGPSPlus](https://github.com/mikalhart/TinyGPSPlus).

<img src="docs/images/mgrs-breakdown.svg" alt="How 38.8977, -77.0365 becomes 18 S UJ 23394 07395" width="100%" />

## Example

```cpp
#include <MGRS.h>

void setup()
{
  Serial.begin(115200);

  MGRSCoordinate position;

  if (latLonToMGRS(38.8977, -77.0365, position))
  {
    Serial.println(position.mgrs);  // 18SUJ2339407395
  }
}

void loop() {}
```

The `examples` folder has three sketches:

- `BasicConversion`: one fixed position to MGRS and UTM.
- `GPSToMGRS`: live position from a GPS module, using TinyGPSPlus.
- `Validation`: checks your board's output against known MGRS strings.

## Supported boards

The library needs a 64-bit `double` and a 32-bit `int`.

| Boards | Status |
|---|---|
| ESP32, ESP32-C3 | `Validation` passes in the QEMU emulator |
| ESP32-S3 | `Validation` passes on hardware (Seeed XIAO ESP32-S3) |
| ESP32-S2, ESP32-C6, ESP8266, SAMD, Due, RP2040, RP2350, Nano 33 BLE, Portenta, Giga, Uno R4, nRF52, STM32 | Compiles, not run |
| Classic AVR: Uno R3, Nano, Mega | Not supported. The build stops with an error, because the results would be wrong |

On Adafruit nRF52 boards, add `#include <Adafruit_TinyUSB.h>` to the examples; that core needs it for
`Serial`.

Reports from other boards are welcome: run `Validation` and open an issue with the output.

## Installation

In the Arduino IDE, open **Library Manager**, search for `MGRS` and install the one by Cold Bore
Research & Development. Or with arduino-cli:

```bash
arduino-cli lib install MGRS
```

The `GPSToMGRS` example also needs `TinyGPSPlus`.

## API

### `bool latLonToMGRS(double latitude, double longitude, MGRSCoordinate &output)`

Converts a position to MGRS. Latitude must be -80 to 84 and longitude -180 to 180. Returns `false`,
and leaves `output` unset, if either is out of range, NaN or infinite.

```cpp
struct MGRSCoordinate
{
    char mgrs[20];       // "18SUJ2339407395"
    int zone;            // UTM zone, 1 to 60
    char band;           // Latitude band letter
    char square[3];      // 100 km square, "UJ"
    char easting[6];     // "23394"
    char northing[6];    // "07395"
    double utmEasting;   // Meters
    double utmNorthing;  // Meters
};
```

### `bool latLonToUTM(double latitude, double longitude, UTMCoordinate &output)`

Converts a position to UTM only. Include `UTM.h`. Same valid range and return value.

```cpp
struct UTMCoordinate
{
    int zone;
    char hemisphere;  // 'N' or 'S'
    double easting;   // Meters
    double northing;  // Meters
};
```

### `int utmZoneForLatLon(double latitude, double longitude)`

Returns the UTM zone, including the Norway and Svalbard exceptions. Include `UTM.h`. It does not
check the range, so pass only values that `latLonToUTM()` would accept.

## Limitations

- **A valid conversion doesn't mean a valid fix.** The library trusts its input. With TinyGPSPlus,
  check `location.age()` as well as `location.isValid()`, which stays true after the signal is
  lost. `GPSToMGRS` shows how.
- Output is always 10 digits (1 m). For a coarser grid, truncate `easting` and `northing`; don't
  round them.
- There is no conversion from MGRS back to latitude and longitude.
- The polar regions (above 84N and below 80S), which use the UPS grid, are not covered.
- Latitude 84 exactly is lettered as band X, and longitude 180 is placed in zone 60. Some other
  tools choose differently.
- For latitudes within about a nanometer south of the equator, the 100 km row letter is wrong. A
  GPS fix can't resolve that.

## Tests

- [tests/host](tests/host/README.md) checks fixed reference strings on a PC.
- [tests/geographiclib](tests/geographiclib/README.md) compares random points with GeographicLib. For
  1.2.0, 15.5 million points gave no wrong grid references, and raw UTM values agreed within 1.1 mm.

This library started in [gps-mgrs-toolkit](https://github.com/ColdBore-RD/gps-mgrs-toolkit), which
has complete GPS sketches for the XIAO ESP32-C3 and ESP32-S3. The first test campaign on the library, 30 million
points against three reference implementations, is written up in
[a differential test of an embedded MGRS library](https://coldborerd.com/articles/mgrs-differential-test/).

## License

MIT. See [LICENSE](LICENSE).
