/* RAC5 role
 * Symbol: func_01A578
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01A330 counts D_001DE790 down to zero and checks D_001DE794 before
 *   calling func_019DC0. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x01A5D0
 */
extern int D_001DE790;
extern int D_001DE794;

void func_01A578(int value)
{
    D_001DE790 = 12;
    D_001DE794 = value;
}
