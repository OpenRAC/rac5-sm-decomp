/* RAC5 role
 * Symbol: func_019408
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_019168 counts D_0019AE98 down to zero and checks D_0019AE9C before
 *   calling func_018B98. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x019430
 */
extern int D_0019AE98;
extern int D_0019AE9C;

void func_019408(int value)
{
    D_0019AE98 = 12;
    D_0019AE9C = value;
}
