/* RAC5 role
 * Symbol: func_041308
 * Name: SetStepAndRefresh
 * Kind: descriptive
 * Subsystem: Object update
 * Confidence: medium
 * Behavior: Sets the step and copies a saved float before refreshing the
 *   object.
 * Evidence: The writes to 0x240 and 0x26C precede the call to func_03A688.
 *   Their units are unknown.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0413E0
 */

typedef struct {
    char pad0[0xD0];
    float vD0;
    char pad1[0x240 - 0xD4];
    float v240;
    char pad2[0x26C - 0x244];
    float v26C;
} T;

void func_03A688(T *a0);

void func_041308(T *a0)
{
    a0->v240 = 0.06f;
    a0->v26C = a0->vD0;
    func_03A688(a0);
}
