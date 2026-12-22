#ifndef MGRS_H
#define MGRS_H

#include <Arduino.h>


// Classic AVR boards (Uno R3, Nano, Mega) have a 32-bit double and a 16-bit
// int. The projection would compile there and return a wrong grid reference,
// so stop the build instead.
static_assert(
    sizeof(double) >= 8 && sizeof(int) >= 4,
    "MGRS needs a 64-bit double and a 32-bit int. Classic AVR boards (Uno R3, Nano, Mega) are not supported."
);


struct MGRSCoordinate
{
    // Complete MGRS string
    // Example: 18SUJ2348065432
    char mgrs[20];

    // UTM zone
    int zone;

    // Latitude band
    char band;

    // 100km grid square
    char square[3];

    // 5 digit easting
    char easting[6];

    // 5 digit northing
    char northing[6];

    // Raw UTM values
    double utmEasting;
    double utmNorthing;
};


bool latLonToMGRS(
    double latitude,
    double longitude,
    MGRSCoordinate &output
);


#endif
