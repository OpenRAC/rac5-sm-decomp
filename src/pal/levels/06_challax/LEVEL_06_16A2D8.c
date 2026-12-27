/* RAC5 role
 * Symbol: func_16A2D8
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Looks up a sound and caches the cosine and positive sine of a 7.2 degree
 *   step.
 * Evidence: The sound key is 0xA3C1CBDB. The first array element holds the cosine and
 *   the second comes from its squared complement.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x16B650
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_00382BF0;
extern float D_00382BE8[2];
extern GDE_Sound *func_1206C0(unsigned int signature);
extern float cosf(float x);

void func_16A2D8(void)
{
    float c;

    D_00382BF0 = func_1206C0(0xa3c1cbdbu);
    c = cosf((0.10471976548433304f * STEP));
    D_00382BE8[1] = __builtin_sqrtf(1.0f - c * c);
    D_00382BE8[0] = c;
}
