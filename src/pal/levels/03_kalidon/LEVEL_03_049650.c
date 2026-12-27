/* RAC5 role
 * Symbol: func_049650
 * Name: PredictsLandingWithinTwelveSteps
 * Kind: descriptive
 * Subsystem: Physics / Ground probe
 * Confidence: medium
 * Behavior: Probes the ground from 0.75 above the object position and takes
 *   the ground height from the returned drop, or 100 below the probe point
 *   when nothing is hit. It then integrates the vertical speed and height for
 *   twelve steps, adding the acceleration field and limiting the fall speed to
 *   0.38 per step. Returns 1 when the predicted height is at or below the
 *   ground height, otherwise 0.
 * Evidence: func_0202D8 receives the drop output, a hit record and the probe
 *   point with a range measured from D_0024A584, and only its low result byte
 *   is tested. The field at 0x1B8 is used as vertical speed and 0x120 as the
 *   per-step change; the type of the object is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x049798
 */

/* LEVEL_03.REL:0x049798 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float D_0024A584;
extern int func_0202D8(float *a, void *b, float *c, int d, int e, float f);

static inline void CopyVec(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

int func_049650(char *o)
{
    float pos[3];
    char buf[0x20];
    float dist;
    float h;
    float vel;
    float y;
    unsigned int i;
    unsigned char ok;

    CopyVec(pos, (float *)(o + 0x30));
    pos[1] = pos[1] + 0.75f;
    ok = func_0202D8(&dist, buf, pos, 120, 0, pos[1] - D_0024A584);
    if (ok) {
        h = pos[1] - dist;
    } else {
        h = pos[1] - 100.0f;
    }
    y = *(float *)(o + 0x34);
    vel = *(float *)(o + 0x1B8);
    for (i = 0; (float)i < (12.000001f / STEP); i++) {
        vel = vel + *(float *)(o + 0x120);
        if (vel < -(0.38f * STEP)) {
            vel = -(0.38f * STEP);
        }
        y = y + vel;
    }
    return y <= h;
}
