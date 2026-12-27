/* RAC5 role
 * Symbol: func_194608
 * Name: EasePlatformTurn
 * Kind: descriptive
 * Subsystem: Objects / Track movement
 * Confidence: high
 * Behavior: Advances the platform angle through acceleration, steady motion and
 *   braking. Returns one without writing an angle when time reaches 109.03126 frames.
 * Evidence: UpdateTurningPlatformWithRider uses this curve. The quadratic sections meet
 *   the linear section at 12.5 and 96.53126 frames.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x195A30
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct T { char pad[0x70]; float t; };

int func_194608(struct T *o, float *out)
{
    float t;
    float u;

    t = o->t + 1.0f;
    o->t = t;
    if (t >= 109.03126f) {
        return 1;
    }
    if (t < (15.0f / STEP)) {
        *out = t * t * (0.000387851003324613f * STEP * STEP);
    } else if (t < 96.53126f) {
        *out = (t - (15.0f / STEP)) * (0.011635529808700085f * STEP) + 0.08726648f;
    } else {
        u = 109.03126f - t;
        *out = 1.3478307723999023f - u * u * (0.000387851003324613f * STEP * STEP);
    }
    return 0;
}
