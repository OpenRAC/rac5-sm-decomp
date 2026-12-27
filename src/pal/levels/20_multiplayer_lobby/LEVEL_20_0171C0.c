/* RAC5 role
 * Symbol: func_0171C0
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_016F20 counts D_000FD580 down to zero and checks D_000FD584 before
 *   calling func_016950. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0171E8
 */
extern int D_000FD580;
extern int D_000FD584;

void func_0171C0(int value)
{
    D_000FD580 = 12;
    D_000FD584 = value;
}
