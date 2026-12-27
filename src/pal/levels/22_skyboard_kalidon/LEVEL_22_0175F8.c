/* RAC5 role
 * Symbol: func_0175F8
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_0173B0 counts D_0014E790 down to zero and checks D_0014E794 before
 *   calling func_016E40. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x017650
 */
extern int D_0014E790;
extern int D_0014E794;

void func_0175F8(int value)
{
    D_0014E790 = 12;
    D_0014E794 = value;
}
