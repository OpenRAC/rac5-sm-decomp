/* RAC5 role
 * Symbol: func_0195D0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_019388 counts D_001C0090 down to zero and checks D_001C0094 before
 *   calling func_018E18. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x019628
 */
extern int D_001C0090;
extern int D_001C0094;

void func_0195D0(int value)
{
    D_001C0090 = 12;
    D_001C0094 = value;
}
