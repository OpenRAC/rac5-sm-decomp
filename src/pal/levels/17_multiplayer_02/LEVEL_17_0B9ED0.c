/* RAC5 role
 * Symbol: func_0B9ED0
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0AAED8 calls this on menu close. D_001A29C0 is also used by
 *   func_0B9260. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0BABC8
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001A29C0[];
extern int D_001A270C;
extern int func_0A4590(int a);
extern int func_018588(void);
extern void func_079DA0(int);

void func_0B9ED0(void)
{
    D_001A29C0[D_001A270C].f = 3;
    func_0A4590(7);
    if (func_018588() != 0) {
        func_079DA0(2);
    }
}
