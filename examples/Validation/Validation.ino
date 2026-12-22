// Checks the library against known MGRS strings on your board.
// Every line should start with PASS.

#include <string.h>
#include <MGRS.h>

struct TestPoint
{
  const char *name;
  double latitude;
  double longitude;
  const char *expected;
};

static const TestPoint tests[] = {
  {"White House",             38.8977,    -77.0365,   "18SUJ2339407395"},
  {"Baltimore",               39.2904,    -76.6122,   "18SUJ6096550242"},
  {"London",                  51.5074,     -0.1278,   "30UXC9931610163"},
  {"Tokyo",                   35.6762,    139.6503,   "54SUE7785548874"},
  {"Sydney",                 -33.8688,    151.2093,   "56HLH3436850948"},
  {"Denver",                  39.7392,   -104.9903,   "13SED0083198811"},
  {"San Francisco",           37.7749,   -122.4194,   "10SEG5113080998"},
  {"Anchorage",               61.2181,   -149.9003,   "06VUN4424790536"},
  {"Norway zone exception",   60.0,         3.0,      "32VJM6564066593"},
  {"Svalbard zone exception", 78.184959,   32.234474, "35XPG1949384358"},
};

void setup()
{
  Serial.begin(115200);
  delay(3000);

  int failures = 0;

  for (const TestPoint &test : tests)
  {
    MGRSCoordinate position;
    const bool converted = latLonToMGRS(test.latitude, test.longitude, position);
    const bool pass = converted && strcmp(position.mgrs, test.expected) == 0;

    if (!pass)
    {
      failures++;
    }

    Serial.print(pass ? "PASS  " : "FAIL  ");
    Serial.print(test.name);
    Serial.print(": ");
    Serial.print(converted ? position.mgrs : "not converted");
    Serial.print(", expected ");
    Serial.println(test.expected);
  }

  Serial.println(failures == 0 ? "ALL PASS" : "FAILED");
}

void loop() {}
