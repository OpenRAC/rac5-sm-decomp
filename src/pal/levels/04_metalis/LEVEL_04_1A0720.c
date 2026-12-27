/* RAC5 role
 * Symbol: func_1A0720
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_00224870. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1A1B78
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    float f_04;
    int f_08;
} V;

extern int D_0023DD78;

void func_1A0720(V *a0)
{
    a0->f_04 = (5.0f * STEP);
    a0->f_00 = D_0023DD78;
    a0->f_08 = 0;
}
