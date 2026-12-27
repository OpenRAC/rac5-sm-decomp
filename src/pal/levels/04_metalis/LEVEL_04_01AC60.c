/* RAC5 role
 * Symbol: func_01AC60
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01AA18 counts D_00208590 down to zero and checks D_00208594 before
 *   calling func_01A4A8. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x01ACB8
 */
extern int D_00208590;
extern int D_00208594;

void func_01AC60(int value)
{
    D_00208590 = 12;
    D_00208594 = value;
}
