/* RAC5 role
 * Symbol: func_0D1C20
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0C2EA0 calls this on menu close. D_002164D8 is also used by
 *   func_0D10A0. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D29A8
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_002164D8[];
extern int D_00216224;
extern int func_0BC930(int index);
extern int func_01B1F8(void);
extern void func_08E718(int);

void func_0D1C20(void)
{
    D_002164D8[D_00216224].f = 3;
    func_0BC930(7);
    if (func_01B1F8() != 0) {
        func_08E718(2);
    }
}
