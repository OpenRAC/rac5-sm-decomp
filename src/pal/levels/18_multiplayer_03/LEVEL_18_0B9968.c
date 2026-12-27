/* RAC5 role
 * Symbol: func_0B9968
 * Name: CloseQuickSelectSlot
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: medium
 * Behavior: Sets the current slot's request to three and plays menu cue seven. Requests
 *   mode two when the game state check succeeds.
 * Evidence: func_0AA970 calls this on menu close. D_001B0840 is also used by
 *   func_0B8CF8. The meaning of mode two is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0BA660
 */
struct R { char pad[0x2c]; int f; char pad2[0x6c - 0x30]; };
extern struct R D_001B0840[];
extern int D_001B058C;
extern int func_0A40A8(int a);
extern int func_018250(void);
extern void func_078CA8(int);

void func_0B9968(void)
{
    D_001B0840[D_001B058C].f = 3;
    func_0A40A8(7);
    if (func_018250() != 0) {
        func_078CA8(2);
    }
}
