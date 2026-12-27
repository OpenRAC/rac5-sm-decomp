/* RAC5 role
 * Symbol: func_0AB8D8
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_09CBD8 calls this on menu close. D_00156198 is also used by
 *   func_0AADD8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0AC5B0
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_00156198[];
extern int D_00155EE4;
extern int func_096530(int index);
extern int func_016A80(void);
extern void func_06C4C8(int);

void func_0AB8D8(void)
{
    D_00156198[D_00155EE4].f = 3;
    func_096530(7);
    if (func_016A80() != 0) {
        func_06C4C8(2);
    }
}
