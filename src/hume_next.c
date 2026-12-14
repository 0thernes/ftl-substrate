#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Recurrent follower (a diagonal SSM, the same recurrence as SCAN),
   a router with a fixed-schedule ablation, and a goal that is unreachable
   unless an episodic slot is read. Not an LLM. */

static double ssm_act(double *h, double kp, double a, double obs) {
    *h = a * (*h) + obs;
    return tanh(kp * (*h));
}

static double follow_err(double kp, double a, double speed) {
    double x = 0, v = 0, h = 0, err = 0;
    int t;
    for (t = 0; t < 40; t++) {
        double tx = speed * t * 0.05;
        double force = ssm_act(&h, kp, a, tx - x);
        v = 0.9 * v + force * 0.1;
        x += v * 0.1;
        err += fabs(tx - x);
    }
    return err / 40.0;
}

/* Fit a weight so high novelty routes to memory (2) and low novelty stays on motor (1).
   The ablation (learned = 0) ignores the weight and always returns motor. */
static double train_router(void) {
    double w = 0;
    int step;
    for (step = 0; step < 40; step++) {
        double nov = (step & 1) ? 0.9 : 0.1;
        int want = nov > 0.35 ? 2 : 1;
        int got = (w * nov > 0.2) ? 2 : 1;
        if (got != want) w += (want == 2) ? 0.2 : -0.2;
    }
    return w;
}

static int route(double novelty, int learned, double w) {
    if (!learned) return 1;
    return (w * novelty > 0.2) ? 2 : 1;
}

/* Remembered place. Without the slot the agent walks toward 0. */
static double composed(int use_memory, double remembered) {
    double goal = use_memory ? remembered : 0;
    double x = 0, v = 0;
    int t;
    for (t = 0; t < 30; t++) {
        double force = tanh(2.0 * (goal - x) - 0.5 * v);
        v = 0.85 * v + force * 0.15;
        x += v * 0.15;
    }
    return fabs(remembered - x);
}

int fsa_hume2_selftest(FILE *err) {
    int fails = 0;
    double zero, fit, best = 1e300, bk = 0.2, ba = 0.5;
    double ks[] = {0.2, 0.5, 1.0, 1.5};
    double as[] = {0.2, 0.5, 0.8};
    int i, j, hi = 0, lo = 0;
#define R(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "hume2 FAIL %s\n", #c);                                    \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    zero = follow_err(0, 0, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            double e = follow_err(ks[i], as[j], 1);
            if (e < best) {
                best = e;
                bk = ks[i];
                ba = as[j];
            }
        }
    }
    fit = follow_err(bk, ba, 1.4);
    R(best < zero);
    R(follow_err(bk, ba, 1.4) <= follow_err(0.2, 0.2, 1.4) + 1e-9);
    R(fit > 0);
    {
        double w = train_router();
        R(w > 0.2);
        R(route(0.9, 1, w) == 2 && route(0.9, 0, w) == 1);
        R(route(0.1, 1, w) == 1);
        hi = route(0.9, 1, w);
        lo = route(0.1, 1, w);
    }
    R(hi != lo);
    R(composed(1, 2.5) < composed(0, 2.5));
    R(composed(1, 2.5) < 0.5);
    (void)fit;
    return fails;
#undef R
}
