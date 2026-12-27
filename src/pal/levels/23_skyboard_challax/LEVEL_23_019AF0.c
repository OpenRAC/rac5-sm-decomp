/* RAC5 role
 * Symbol: func_019AF0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_0198A8 counts D_001C2810 down to zero and checks D_001C2814 before
 *   calling func_019338. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x019B48
 */
extern int D_001C2810;
extern int D_001C2814;

void func_019AF0(int value)
{
    D_001C2810 = 12;
    D_001C2814 = value;
}
