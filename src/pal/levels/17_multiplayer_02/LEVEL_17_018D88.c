/* RAC5 role
 * Symbol: func_018D88
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_018AE8 counts D_0018E498 down to zero and checks D_0018E49C before
 *   calling func_018518. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x018DB0
 */
extern int D_0018E498;
extern int D_0018E49C;

void func_018D88(int value)
{
    D_0018E498 = 12;
    D_0018E49C = value;
}
