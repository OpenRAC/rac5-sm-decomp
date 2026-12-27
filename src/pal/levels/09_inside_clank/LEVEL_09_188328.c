/* RAC5 role
 * Symbol: func_188328
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_0020D250. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1897A8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f00;
    float f04;
    int f08;
} V;

extern int D_0020D250;

void func_188328(V *a0)
{
    a0->f04 = (5.0f * STEP);
    a0->f00 = D_0020D250;
    a0->f08 = 0;
}
