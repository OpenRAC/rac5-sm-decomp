/* RAC5 role
 * Symbol: func_0D6238
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0C74B8 calls this on menu close. D_0024A3D8 is also used by
 *   func_0D56B8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D6FC0
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_0024A3D8[];
extern int D_0024A124;
extern int func_0C0F10(int a);
extern int func_01B210(void);
extern void func_08FE38(int);

void func_0D6238(void)
{
    D_0024A3D8[D_0024A124].f = 3;
    func_0C0F10(7);
    if (func_01B210() != 0) {
        func_08FE38(2);
    }
}
