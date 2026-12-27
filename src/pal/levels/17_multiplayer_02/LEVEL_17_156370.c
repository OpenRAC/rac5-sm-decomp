/* RAC5 role
 * Symbol: f
 * Name: FillValueTriple
 * Kind: inferred
 * Subsystem: State
 * Confidence: medium
 * Behavior: Writes a shared word, a scaled float and zero to three adjacent
 *   fields.
 * Evidence: The first word comes from D_001C7A38. The units of the float are
 *   unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1576E0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int a;
    float b;
    int c;
} Vec;

extern int D_001C7A38;

void f(Vec *a0)
{
    a0->b = (5.0f * STEP);
    a0->a = D_001C7A38;
    a0->c = 0;
}
