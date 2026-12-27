/* RAC5 role
 * Symbol: func_117970
 * Name: UpdateSpeedSurfacePhases
 * Kind: descriptive
 * Subsystem: Skyboard / Speed surface
 * Confidence: medium
 * Behavior: Adds 1.0 to four phase counters of the object and wraps them at
 *   12, about 7.8, 39 and 18. It then stores the first two as fractions of
 *   their periods, and for the last two the cosine of the phase angle scaled
 *   to the range from 0 to 1.
 * Evidence: The callers LEVEL_22_1177A0 and LEVEL_23_140AF8 belong to the
 *   source file AirRaceSpeedSurface. The body only touches the record at 0x58
 *   of the object and calls cosf. What the four derived values drive is not
 *   established.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x118BD8
 */

/* LEVEL_22.REL:0x118BD8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Phases {
    char pad_00[0xE4];
    float counters[4];
    float ratios[2];
    float sways[2];
} Phases;

typedef struct Object {
    char pad_00[0x58];
    Phases *phases;
} Object;

extern float cosf(float x);

static __inline__ float Wrap(float *value, float low, float high)
{
    float v = *value;

    if (v < low) {
        *value = high - (low - v);
        v = *value;
    } else if (v > high) {
        *value = low + (v - high);
        v = *value;
    }
    return v;
}

void func_117970(Object *object)
{
    Phases *phases = object->phases;

    phases->counters[0] += 1.0f;
    Wrap(&phases->counters[0], 0.0f, 10.0f);
    phases->counters[1] += 1.0f;
    Wrap(&phases->counters[1], 0.0f, 6.5f);
    phases->counters[2] += 1.0f;
    Wrap(&phases->counters[2], 0.0f, 32.5f);
    phases->counters[3] += 1.0f;
    Wrap(&phases->counters[3], 0.0f, (18.0f / STEP));
    phases->ratios[0] = phases->counters[0] / 10.0f;
    phases->ratios[1] = phases->counters[1] / 6.5f;
    phases->sways[0] = cosf(phases->counters[2] * 6.2831855f / 32.5f) * 0.5f + 0.5f;
    phases->sways[1] = cosf(phases->counters[3] * 6.2831855f / (18.0f / STEP)) * 0.5f + 0.5f;
}
