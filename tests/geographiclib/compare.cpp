// Compares the library with GeographicLib on random points. Build and usage: README.md
#include <GeographicLib/MGRS.hpp>
#include <GeographicLib/UTMUPS.hpp>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include "MGRS.h"
#include "UTM.h"
using namespace GeographicLib;

static long long n, exact, off1, zoneDiff, bad, rejected;
static double maxErr;
static int shown;

static void show(const char *why, double la, double lo, const char *a, const std::string &b)
{
    if (shown++ < 25) printf("  %s lat=%.17g lon=%.17g ours=%s ref=%s\n", why, la, lo, a, b.c_str());
}

static void one(double la, double lo)
{
    n++;
    MGRSCoordinate c;
    memset(&c, 0x5a, sizeof c);
    UTMCoordinate u;
    if (!latLonToMGRS(la, lo, c) || !latLonToUTM(la, lo, u)) { rejected++; show("REJECT", la, lo, "-", ""); return; }
    int z; bool np; double x, y; std::string ref;
    const int wantZone = (la == 84 || lo == 180) ? c.zone : UTMUPS::STANDARD;
    try {
        UTMUPS::Forward(la, lo, z, np, x, y, wantZone);
        // GeographicLib reports southern northings with the false northing included, as we do
        MGRS::Forward(z, np, x, y, la, 5, ref);
    } catch (const std::exception &e) { bad++; show("REFTHROW", la, lo, c.mgrs, e.what()); return; }
    if (z != c.zone || z != u.zone) { zoneDiff++; show("ZONE", la, lo, c.mgrs, ref); return; }
    const double e = std::hypot(u.easting - x, u.northing - y);
    if (e > maxErr) maxErr = e;
    if (strlen(c.mgrs) != 15) { bad++; show("LENGTH", la, lo, c.mgrs, ref); return; }
    if (ref == c.mgrs) { exact++; return; }
    // Allowed: projection noise that crosses a 1 m cell edge (within 5 mm of it)
    const double ex = std::fabs(x - std::round(x)), ny = std::fabs(y - std::round(y));
    if (e < 0.005 && (ex < 0.005 || ny < 0.005)) off1++;
    else { bad++; show("MISMATCH", la, lo, c.mgrs, ref); }
}

int main(int argc, char **argv)
{
    if (argc != 3) { printf("usage: compare <seed> <points>\n"); return 2; }
    const unsigned long seed = strtoul(argv[1], nullptr, 10);
    const long pts = atol(argv[2]);
    std::mt19937_64 g(seed);
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(g); };

    for (long i = 0; i < pts; i++) {
        switch (i % 5) {
        case 0: case 1: one(U(-80, 84), U(-180, 180)); break;
        case 2: one(U(56, 64), U(-1, 13)); break;            // Norway and its edges
        case 3: one(U(71.5, 84), U(-1, 43)); break;          // Svalbard and its edges
        case 4: {                                            // hug band and zone lines
            double la = -80 + 8 * std::floor(U(0, 21)) + U(-1e-6, 1e-6);
            double lo = -180 + 3 * std::floor(U(0, 121)) + U(-1e-6, 1e-6);
            if (la > 84) la = 84;
            if (la < -80) la = -80;
            if (lo > 180) lo = 180;
            if (lo < -180) lo = -180;
            one(la, lo); break; }
        }
    }
    // every whole-degree corner, exact
    if (seed == 1)
        for (int la = -80; la <= 84; la++)
            for (int lo = -180; lo <= 180; lo++) one(la, lo);

    printf("seed %lu n=%lld exact=%lld edge_rounding=%lld zoneDiff=%lld bad=%lld rejected=%lld maxErr_mm=%.4f\n",
           seed, n, exact, off1, zoneDiff, bad, rejected, maxErr * 1000);
    return (zoneDiff || bad || rejected) ? 1 : 0;
}
