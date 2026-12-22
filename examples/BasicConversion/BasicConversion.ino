// Converts one fixed position to MGRS and UTM. No GPS module needed.

#include <MGRS.h>
#include <UTM.h>

void setup()
{
  Serial.begin(115200);
  delay(3000);

  const double latitude = 38.8977;   // White House
  const double longitude = -77.0365;

  MGRSCoordinate position;

  if (latLonToMGRS(latitude, longitude, position))
  {
    Serial.print("MGRS:   ");
    Serial.println(position.mgrs);    // 18SUJ2339407395
    Serial.print("Zone:   ");
    Serial.println(position.zone);    // 18
    Serial.print("Band:   ");
    Serial.println(position.band);    // S
    Serial.print("Square: ");
    Serial.println(position.square);  // UJ
  }
  else
  {
    Serial.println("Outside MGRS range (80S to 84N)");
  }

  // UTM only, without the MGRS lettering
  UTMCoordinate utm;

  if (latLonToUTM(latitude, longitude, utm))
  {
    Serial.print("UTM:    ");
    Serial.print(utm.zone);
    Serial.print(utm.hemisphere);
    Serial.print(" ");
    Serial.print(utm.easting, 2);
    Serial.print(" E ");
    Serial.print(utm.northing, 2);
    Serial.println(" N");
  }
}

void loop() {}
