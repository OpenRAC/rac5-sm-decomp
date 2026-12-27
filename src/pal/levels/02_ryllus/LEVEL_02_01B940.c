/* RAC5 role
 * Symbol: func_01B940
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01B6F8 counts D_00204090 down to zero and checks D_00204094 before
 *   calling func_01B188. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x01B998
 */
extern int D_00204090;
extern int D_00204094;

void func_01B940(int value)
{
    D_00204090 = 12;
    D_00204094 = value;
}
