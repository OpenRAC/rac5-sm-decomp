/* RAC5 role
 * Symbol: func_177730
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_001F4248. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x178B28
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int i0;
    float f4;
    int i8;
} Rec;

extern int D_001F4248;

void func_177730(Rec *a0)
{
    a0->f4 = (5.0f * STEP);
    a0->i0 = D_001F4248;
    a0->i8 = 0;
}
