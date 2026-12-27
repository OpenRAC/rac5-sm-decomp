/* RAC5 role
 * Symbol: func_01A3D0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01A188 counts D_001D9210 down to zero and checks D_001D9214 before
 *   calling func_019C18. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x01A428
 */
extern int D_001D9210;
extern int D_001D9214;

void func_01A3D0(int value)
{
    D_001D9210 = 12;
    D_001D9214 = value;
}
