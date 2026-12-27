/* RAC5 role
 * Symbol: func_04C768
 * Name: SetStepAndRefresh
 * Kind: descriptive
 * Subsystem: Object update
 * Confidence: medium
 * Behavior: Sets the step and copies a saved float before refreshing the
 *   object.
 * Evidence: The writes to 0x240 and 0x26C precede the call to func_0486A0.
 *   Their units are unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x04C8D0
 */

typedef struct {
    char pad0[0xD0];
    float fD0;
    char pad1[0x240 - 0xD4];
    float f240;
    char pad2[0x26C - 0x244];
    float f26C;
} S;

void func_044B80(S *s);

void func_04C768(S *s)
{
    s->f240 = 0.06f;
    s->f26C = s->fD0;
    func_044B80(s);
}
