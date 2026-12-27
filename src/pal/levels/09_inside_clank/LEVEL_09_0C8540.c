/* RAC5 role
 * Symbol: func_0C8540
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0B9840 calls this on menu close. D_001EB318 is also used by
 *   func_0C7A40. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C92C8
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001EB318[];
extern int D_001EB064;
extern int func_0B32D0(int index);
extern int func_019C88(void);
extern void func_0847A0(int);

void func_0C8540(void)
{
    D_001EB318[D_001EB064].f = 3;
    func_0B32D0(7);
    if (func_019C88() != 0) {
        func_0847A0(2);
    }
}
