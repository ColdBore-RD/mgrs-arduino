# Host test

Runs the library on a PC against fixed reference strings, so a math change can be checked without
flashing a board. `shim/Arduino.h` is an empty stand-in for the Arduino header.

Run from the repo root:

```bash
g++ -std=c++11 -Wall -Wextra -Itests/host/shim -Isrc tests/host/host_test.cpp src/MGRS.cpp src/UTM.cpp -o host_test && ./host_test
```

Exit code 0 and `ALL PASS` means every reference string matched.
