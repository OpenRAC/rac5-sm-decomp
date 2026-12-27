/* RAC5 role
 * Symbol: func_0F51C8
 * Name: StartSceneFade
 * Kind: descriptive
 * Subsystem: Giant Clank / Scene update
 * Confidence: high
 * Behavior: Switches the Giant Clank scene to state three with 75 frames remaining.
 * Evidence: func_0F5360 uses the same state and divides the countdown by 75 to compute
 *   fade progress.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F63F0
 */
typedef struct {
    char pad[0x44040];
    int i;
    float f;
} Big;

extern Big D_002A8B58;

void func_0F51C8(void)
{
    Big *p = &D_002A8B58;
    p->i = 3;
    p->f = 75.0f;
}
