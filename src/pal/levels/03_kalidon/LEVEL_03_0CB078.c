/* RAC5 role
 * Symbol: func_0CB078
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0BC378 calls this on menu close. D_00219B98 is also used by
 *   func_0CA578. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0CBE00
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_00219B98[];
extern int D_002198E4;
extern int func_0B5E08(int index);
extern int func_01A600(void);
extern void func_087C40(int);

void func_0CB078(void)
{
    D_00219B98[D_002198E4].f = 3;
    func_0B5E08(7);
    if (func_01A600() != 0) {
        func_087C40(2);
    }
}
