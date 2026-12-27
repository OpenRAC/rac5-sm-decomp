/* RAC5 role
 * Symbol: func_01AD48
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01AB00 counts D_00207A90 down to zero and checks D_00207A94 before
 *   calling func_01A590. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x01ADA0
 */
extern int D_00207A90;
extern int D_00207A94;

void func_01AD48(int value)
{
    D_00207A90 = 12;
    D_00207A94 = value;
}
