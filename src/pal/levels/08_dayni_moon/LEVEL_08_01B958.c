/* RAC5 role
 * Symbol: func_01B958
 * Name: ScheduleModeChange
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Set a 12-frame delay and store whether to request mode 5 when the delay ends.
 * Evidence: func_01B710 counts D_00237F90 down to zero and checks D_00237F94 before
 *   calling func_01B1A0. A zero argument suppresses the request.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x01B9B0
 */
extern int D_00237F90;
extern int D_00237F94;

void func_01B958(int value)
{
    D_00237F90 = 12;
    D_00237F94 = value;
}
