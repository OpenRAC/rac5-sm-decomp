/* RAC5 role
 * Symbol: func_0CB290
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0BC590 calls this on menu close. D_00201518 is also used by
 *   func_0CA790. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0CC018
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_00201518[];
extern int D_00201264;
extern int func_0B6020(int index);
extern int func_01A898(void);
extern void func_087DE8(int);

void func_0CB290(void)
{
    D_00201518[D_00201264].f = 3;
    func_0B6020(7);
    if (func_01A898() != 0) {
        func_087DE8(2);
    }
}
