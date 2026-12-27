/* RAC5 role
 * Symbol: func_0197E0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_019598 counts D_001DE310 down to zero and checks D_001DE314 before
 *   calling func_019028. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x019838
 */
extern int D_001DE310;
extern int D_001DE314;

void func_0197E0(int value)
{
    D_001DE310 = 12;
    D_001DE314 = value;
}
