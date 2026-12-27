/* RAC5 role
 * Symbol: func_01A660
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01A418 counts D_001F8410 down to zero and checks D_001F8414 before
 *   calling func_019EA8. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x01A6B8
 */
extern int D_001F8410;
extern int D_001F8414;

void func_01A660(int value)
{
    D_001F8410 = 12;
    D_001F8414 = value;
}
