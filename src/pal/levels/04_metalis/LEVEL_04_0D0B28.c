/* RAC5 role
 * Symbol: func_0D0B28
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0C1DA8 calls this on menu close. D_0021A9D8 is also used by
 *   func_0CFFA8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D18B0
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_0021A9D8[];
extern int D_0021A724;
extern int func_0BB828(int index);
extern int func_01A518(void);
extern void func_08B080(int);

void func_0D0B28(void)
{
    D_0021A9D8[D_0021A724].f = 3;
    func_0BB828(7);
    if (func_01A518() != 0) {
        func_08B080(2);
    }
}
