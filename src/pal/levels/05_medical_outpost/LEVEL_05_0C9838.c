/* RAC5 role
 * Symbol: func_0C9838
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0BAB38 calls this on menu close. D_001F0898 is also used by
 *   func_0C8D38. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0CA5B0
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001F0898[];
extern int D_001F05E4;
extern int func_0B45C8(int a);
extern int func_019E30(void);
extern void func_085740(int);

void func_0C9838(void)
{
    D_001F0898[D_001F05E4].f = 3;
    func_0B45C8(7);
    if (func_019E30() != 0) {
        func_085740(2);
    }
}
