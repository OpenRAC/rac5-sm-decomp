/* RAC5 role
 * Symbol: func_114DB0
 * Name: DelayBothPlayersInput
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Optionally sets up a display element, then suppresses input for 16 frames in
 *   each of the two menu slots.
 * Evidence: func_0B8800 selects each slot and func_0B83B8 writes the delay that
 *   func_0B8CF8 checks before using input.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x115FE8
 */
extern void func_094178(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_029008(void);
extern int func_0B8800(int a0);
extern void func_0B83B8(int a0);

void func_114DB0(int a0)
{
    int i;

    if (a0 != 0) {
        func_094178(0, 0x80000000u, 0x26, 0x26, 2, 0);
    }
    func_029008();
    i = 0;
    do {
        func_0B8800(i);
        i++;
        func_0B83B8(16);
    } while (i < 2);
}
