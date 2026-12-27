/* RAC5 role
 * Symbol: func_0C20C8
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0B3330 calls this on menu close. D_001D4918 is also used by
 *   func_0C15C8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C2DE0
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001D4918[];
extern int D_001D4664;
extern int func_0ACDE8(int index);
extern int func_0193A8(void);
extern void func_07DCA8(int);

void func_0C20C8(void)
{
    D_001D4918[D_001D4664].f = 3;
    func_0ACDE8(7);
    if (func_0193A8() != 0) {
        func_07DCA8(2);
    }
}
