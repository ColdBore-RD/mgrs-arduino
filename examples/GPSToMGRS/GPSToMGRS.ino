// Prints the live MGRS position from an NMEA GPS module once a second.
// Needs the TinyGPSPlus library (Library Manager: "TinyGPSPlus").
//
// Wiring: GPS TX -> board RX, GPS RX -> board TX, common ground.

#include <TinyGPSPlus.h>
#include <MGRS.h>

static const unsigned long GPS_BAUD = 9600;

// A fix older than this is treated as lost
static const unsigned long MAX_FIX_AGE_MS = 2000;

#if defined(ESP32)
// ESP32 boards route Serial1 to any pins. Change these to match your wiring.
#if defined(CONFIG_IDF_TARGET_ESP32S3)
static const int GPS_RX_PIN = 44;  // XIAO ESP32-S3 D7, to GPS TX
static const int GPS_TX_PIN = 43;  // XIAO ESP32-S3 D6, to GPS RX
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
static const int GPS_RX_PIN = 20;  // XIAO ESP32-C3 D7, to GPS TX
static const int GPS_TX_PIN = 21;  // XIAO ESP32-C3 D6, to GPS RX
#else
static const int GPS_RX_PIN = 16;
static const int GPS_TX_PIN = 17;
#endif
#endif

#if defined(ARDUINO_ARCH_STM32)
// The STM32 core sets up only the default port, so create one for the GPS.
// Change the pins to match your board and wiring.
decltype(Serial1) GPSSerial(PA10, PA9);  // RX (to GPS TX), TX (to GPS RX)
#else
#define GPSSerial Serial1
#endif

TinyGPSPlus gps;
unsigned long lastPrint = 0;

void setup()
{
  Serial.begin(115200);

#if defined(ESP32)
  GPSSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
#else
  // Boards with a second hardware serial port. The ESP8266's Serial1 can only
  // transmit, so use another port there.
  GPSSerial.begin(GPS_BAUD);
#endif
}

void loop()
{
  while (GPSSerial.available())
  {
    gps.encode(GPSSerial.read());
  }

  if (millis() - lastPrint < 1000)
  {
    return;
  }
  lastPrint = millis();

  // isValid() stays true after the signal is lost, so check the age as well.
  // Without it an old position would keep printing as if it were current.
  if (!gps.location.isValid() || gps.location.age() > MAX_FIX_AGE_MS)
  {
    Serial.println("Waiting for a fix");
    return;
  }

  MGRSCoordinate position;

  if (latLonToMGRS(gps.location.lat(), gps.location.lng(), position))
  {
    Serial.println(position.mgrs);
  }
  else
  {
    Serial.println("Outside MGRS range (80S to 84N)");
  }
}
