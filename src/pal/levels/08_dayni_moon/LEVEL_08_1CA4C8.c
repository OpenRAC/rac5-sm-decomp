/* RAC5 role
 * Symbol: func_1CA4C8
 * Name: RotateObjectAxes
 * Kind: descriptive
 * Subsystem: Math / Rotation
 * Confidence: high
 * Behavior: Turns two basis vectors in place by 18 degrees and updates the attached
 *   record.
 * Evidence: func_13A840 receives the same pair for input and output, with the cosine of
 *   the scaled angle and its positive sine.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1CB9C0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float cosf(float x);
extern float sqrtf(float x);
extern void func_13A840(void *a, void *b, void *c, void *d, float, float);
extern void func_2200D8(char *record);

void func_1CA4C8(char *o)
{
    char *rec = *(char **)(o + 0x58);
    float c;
    float s;

    c = cosf((0.2617993950843811f * STEP));
    s = sqrtf(1.0f - c * c);
    ((int (*)(void *a, void *b, void *c, void *d, float e, float f))func_13A840)(o + 0x10, o + 0x20, o + 0x10, o + 0x20, s, c);
    func_2200D8(rec + 8);
}
