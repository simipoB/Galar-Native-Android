// Sword / Shield 1.3.2: the walkable areas with the stadium crowd built into the room itself (their gfpak in bin/archive/field/area/other holds "audience" materials; checked
//   over every area there, 12-27): the ten gym / Wyndon stadium pitches z_<town>_g<NN>10 and z_pl0110 / z_pl0120. No ob0041..ob0044 model file is opened for these, so only
//   the zone's name tells. A gym's other rooms (_g0101 lobby, _g0102 mission ...) have no crowd. z: what follows "z_" in bin/script/amx/z_<zone>.amx
#pragma once
#include <string.h>
static inline int crowd_zone(const char *z) {
    const char *e = strstr(z, ".amx"); if (!e) return 0;
    size_t n = (size_t)(e - z);
    if (n == 6) return !memcmp(z, "pl0110", 6) || !memcmp(z, "pl0120", 6);
    return n == 11 && !memcmp(z + 5, "_g", 2) && !memcmp(z + 9, "10", 2);
}
