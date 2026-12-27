/* RAC5 role
 * Symbol: func_0BA990
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0AB998 calls this on menu close. D_001AF3C0 is also used by
 *   func_0B9D20. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0BB688
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001AF3C0[];
extern int D_001AF10C;
extern int func_0A50B0(int index);
extern int func_018C08(void);
extern void func_079328(int);

void func_0BA990(void)
{
    D_001AF3C0[D_001AF10C].f = 3;
    func_0A50B0(7);
    if (func_018C08() != 0) {
        func_079328(2);
    }
}
