/* RAC5 role
 * Symbol: func_01B6A0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01B458 counts D_00203710 down to zero and checks D_00203714 before
 *   calling func_01AEE8. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x01B6F8
 */
extern int D_00203710;
extern int D_00203714;

void func_01B6A0(int value)
{
    D_00203710 = 12;
    D_00203714 = value;
}
