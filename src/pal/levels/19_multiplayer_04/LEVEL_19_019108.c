/* RAC5 role
 * Symbol: func_019108
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_018E68 counts D_0019C018 down to zero and checks D_0019C01C before
 *   calling func_018898. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x019130
 */
extern int D_0019C018;
extern int D_0019C01C;

void func_019108(int value)
{
    D_0019C018 = 12;
    D_0019C01C = value;
}
