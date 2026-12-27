/* RAC5 role
 * Symbol: func_176C68
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_001F21A8. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x178070
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    float f_04;
    int f_08;
} Rec;

extern int D_001F21A8;

void func_176C68(Rec *a0)
{
    a0->f_04 = (5.0f * STEP);
    a0->f_00 = D_001F21A8;
    a0->f_08 = 0;
}
