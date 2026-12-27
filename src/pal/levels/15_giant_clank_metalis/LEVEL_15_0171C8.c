/* RAC5 role
 * Symbol: func_0171C8
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_016F80 counts D_00144078 down to zero and checks D_0014407C before
 *   calling func_016A10. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0171F0
 */
extern int D_00144078;
extern int D_0014407C;

void func_0171C8(int value)
{
    D_00144078 = 12;
    D_0014407C = value;
}
