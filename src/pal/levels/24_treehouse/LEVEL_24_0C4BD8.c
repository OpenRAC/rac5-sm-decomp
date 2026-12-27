/* RAC5 role
 * Symbol: func_0C4BD8
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0B5E58 calls this on menu close. D_001D2198 is also used by
 *   func_0C4058. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C5900
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001D2198[];
extern int D_001D1EE4;
extern int func_0AF8B0(int index);
extern int func_018E88(void);
extern void func_081088(int);

void func_0C4BD8(void)
{
    D_001D2198[D_001D1EE4].f = 3;
    func_0AF8B0(7);
    if (func_018E88() != 0) {
        func_081088(2);
    }
}
