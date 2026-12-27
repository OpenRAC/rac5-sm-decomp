/* RAC5 role
 * Symbol: func_0C5B90
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0B6E90 calls this on menu close. D_001F0418 is also used by
 *   func_0C5090. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C6908
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001F0418[];
extern int D_001F0164;
extern int func_0B0848(int a);
extern int func_019098(void);
extern void func_080C60(int);

void func_0C5B90(void)
{
    D_001F0418[D_001F0164].f = 3;
    func_0B0848(7);
    if (func_019098() != 0) {
        func_080C60(2);
    }
}
