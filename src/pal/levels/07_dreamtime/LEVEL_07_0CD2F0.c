/* RAC5 role
 * Symbol: func_0CD2F0
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0BE5F0 calls this on menu close. D_00215818 is also used by
 *   func_0CC7F0. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CE078
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_00215818[];
extern int D_00215564;
extern int func_0B8080(int a);
extern int func_01AF58(void);
extern void func_089EB8(int);

void func_0CD2F0(void)
{
    D_00215818[D_00215564].f = 3;
    func_0B8080(7);
    if (func_01AF58() != 0) {
        func_089EB8(2);
    }
}
