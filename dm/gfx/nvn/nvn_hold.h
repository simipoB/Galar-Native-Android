// Sword / Shield's frame hold in 120 Hz slots (nvn_frame.c vstep_tick) while the screen's own rate moves between 120 and 60 Hz. Pure, tests/t_fstep.c.
#pragma once
#include "nvn_fstep.h"
// The screen shows the app less than 80 Hz (period over 12.5 ms), judged once a frame: changed after half a second at the other rate without a break, so a touch or a
//   menu does not swing the game's step. period 0 (no vsyncs): never slow. A gap in the frames (a pause, the background) starts the half second again
typedef struct { uint64_t since, last; int slow; } hold_screen;
static inline int hold_screen_slow(hold_screen *s, uint64_t period, uint64_t now) {
    int is = period > 12500000ull; uint64_t gap = now - s->last; s->last = now;
    if (!period) { s->since = 0; return s->slow = 0; }
    if (is == s->slow) s->since = 0;
    else if (!s->since || gap > 250000000ull) s->since = now;
    else if (now - s->since >= 500000000ull) { s->slow = is; s->since = 0; }
    return s->slow;
}
// The holds allowed, in the controller's slots. per: 1 = 120 Hz slots (60 / 40 / 30 are 2 / 3 / 4), 2 = those two at a time on a slow screen (60 / 30: 1 / 2; 40 is 30),
//   0 = the game is in 60 Hz slots (60 / 30: 1 / 2)
static inline void hold_range(int per, int turbo, int live30, int cap40, int *kmin, int *kmax) {
    if (per == 1) { *kmin = turbo ? 2 : live30 ? 4 : cap40 ? 3 : 2; *kmax = cap40 && !turbo && !live30 ? 3 : 4; }
    else { *kmin = !turbo && (live30 || (per == 2 && cap40)) ? 2 : 1; *kmax = 2; }
}
// The controller goes over to the other slots (per: the new count) with the hold it had: 3 slots of 120 Hz become 4. Its runs of late and fitting frames start again
static inline void hold_rescale(nvn_fstep *s, int per) {
    double f = per == 2 ? 0.5 : 2;
    if (per == 2) { s->k = (s->k + 1) / 2; s->kmin = (s->kmin + 1) / 2; } else { s->k *= 2; s->kmin *= 2; }
    s->step = s->k; s->debt *= f; s->since *= f; s->late_run = s->fit_run = s->trial = 0;
}
