/* RAC5 role
 * Symbol: func_0A4EC0
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_095EC8 calls this on menu close. D_00111AA0 is also used by
 *   func_0A4250. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A5B48
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_00111AA0[];
extern int D_001117EC;
extern int func_08F6B0(int a);
extern int func_0169C0(void);
extern void func_066F98(int);

void func_0A4EC0(void)
{
    D_00111AA0[D_001117EC].f = 3;
    func_08F6B0(7);
    if (func_0169C0() != 0) {
        func_066F98(2);
    }
}
