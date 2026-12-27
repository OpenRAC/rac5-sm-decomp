/* RAC5 role
 * Symbol: func_0BA268
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0AB270 calls this on menu close. D_001B0540 is also used by
 *   func_0B95F8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0BAF60
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001B0540[];
extern int D_001B028C;
extern int func_0A4928(int a);
extern int func_018908(void);
extern void func_079810(int);

void func_0BA268(void)
{
    D_001B0540[D_001B028C].f = 3;
    func_0A4928(7);
    if (func_018908() != 0) {
        func_079810(2);
    }
}
