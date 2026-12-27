/* RAC5 role
 * Symbol: func_018A50
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_0187B0 counts D_0019C318 down to zero and checks D_0019C31C before
 *   calling func_0181E0. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x018A78
 */
extern int D_0019C318;
extern int D_0019C31C;

void func_018A50(int value)
{
    D_0019C318 = 12;
    D_0019C31C = value;
}
