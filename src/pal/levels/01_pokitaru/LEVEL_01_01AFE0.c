/* RAC5 role
 * Symbol: func_01AFE0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01AD98 counts D_001EF410 down to zero and checks D_001EF414 before
 *   calling func_01A828. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x01B038
 */
extern int D_001EF410;
extern int D_001EF414;

void func_01AFE0(int value)
{
    D_001EF410 = 12;
    D_001EF414 = value;
}
