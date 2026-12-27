/* RAC5 role
 * Symbol: func_0CC6D0
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0BD8E0 calls this on menu close. D_0020A518 is also used by
 *   func_0CBBD0. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CD458
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_0020A518[];
extern int D_0020A264;
extern int func_0B71F8(int index);
extern int func_019F18(void);
extern void func_088150(int);

void func_0CC6D0(void)
{
    D_0020A518[D_0020A264].f = 3;
    func_0B71F8(7);
    if (func_019F18() != 0) {
        func_088150(2);
    }
}
