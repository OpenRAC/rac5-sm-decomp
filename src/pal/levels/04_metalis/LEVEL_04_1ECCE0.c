/* RAC5 role
 * Symbol: func_1ECCE0
 * Name: StepWavingBeam
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Advances a waving beam by one step. It adds 0.1 to the angle at
 *   0x48 of the beam and brings a value outside the range from minus two pi to
 *   two pi back into it. When the beam has a motion record, it also adds 0.1
 *   to the phase of that record. Returns nothing.
 * Evidence: No direct call exists: LEVEL_01:0x1D5D98 passes the address as
 *   the second callback of the beam type, next to its vertex callback
 *   LEVEL_01:0x1D6010, which reads the phase of the same motion record. No
 *   reader of the angle was found in these functions.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1EE188
 */

/* LEVEL_04.REL:0x1EE188 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Motion {
    float phase;
} Motion;

typedef struct Settings {
    char pad00[0x34];
    float angle;
    int f38;
    Motion *motion;
    int f40;
} Settings;

typedef struct Beam {
    char pad00[0x14];
    Settings settings;
} Beam;

static __inline__ void Wrap(float *value, float low, float high)
{
    if (*value < low) {
        *value = high - (low - *value);
    } else if (high < *value) {
        *value = *value - high + low;
    }
}

void func_1ECCE0(Beam *beam)
{
    Settings *settings = &beam->settings;

    settings->angle += (0.10000000894069672f * STEP);
    Wrap(&beam->settings.angle, -6.2831854820251465f, 6.2831854820251465f);
    if (settings->motion != 0) {
        settings->motion->phase += (0.10000000894069672f * STEP);
    }
}
