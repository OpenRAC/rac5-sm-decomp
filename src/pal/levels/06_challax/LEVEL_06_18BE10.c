/* RAC5 role
 * Symbol: func_18BE10
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_00224870. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x18D2F8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    float f_04;
    int f_08;
} V;

extern int D_002129A0;

void func_18BE10(V *a0)
{
    a0->f_04 = (5.0f * STEP);
    a0->f_00 = D_002129A0;
    a0->f_08 = 0;
}
