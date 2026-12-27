/* RAC5 role
 * Symbol: func_158558
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_001D5C98. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1598B8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    float f_04;
    int f_08;
} Rec;

extern int D_001D5C98;

void func_158558(Rec *a0)
{
    a0->f_04 = (5.0f * STEP);
    a0->f_00 = D_001D5C98;
    a0->f_08 = 0;
}
