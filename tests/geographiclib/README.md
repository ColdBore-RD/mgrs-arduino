# Comparison with GeographicLib

Converts random points with this library and with
[GeographicLib](https://geographiclib.sourceforge.io/), and fails on any different grid reference.
40% of the points cover the whole range; the rest concentrate on Norway, Svalbard, and zone and
band edges. Seed 1 also checks every whole-degree corner.

On Debian or Ubuntu, from the repo root:

```bash
sudo apt install g++ libgeographiclib-dev
g++ -std=c++17 -O2 -Itests/host/shim -Isrc tests/geographiclib/compare.cpp src/MGRS.cpp src/UTM.cpp -lGeographicLib -o compare
./compare 1 5000000   # seed, number of points
```

- `exact`: the strings are identical.
- `edge_rounding`: the strings differ, but the point is within 5 mm of a 1 m cell edge and the two
  projections agree within 5 mm. Accepted.
- `zoneDiff`, `bad`, `rejected`: failures. All must be 0.

At latitude 84 and longitude 180, where tools choose zones differently, GeographicLib is told to use
this library's zone.
