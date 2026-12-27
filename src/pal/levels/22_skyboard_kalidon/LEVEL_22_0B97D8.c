/* RAC5 role
 * Symbol: func_0B97D8
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0AAA40 calls this on menu close. D_00160898 is also used by
 *   func_0B8CD8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0BA4F0
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_00160898[];
extern int D_001605E4;
extern int func_0A4570(int index);
extern int func_016EB0(void);
extern void func_079200(int);

void func_0B97D8(void)
{
    D_00160898[D_001605E4].f = 3;
    func_0A4570(7);
    if (func_016EB0() != 0) {
        func_079200(2);
    }
}
