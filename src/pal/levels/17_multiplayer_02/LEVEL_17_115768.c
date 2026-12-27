/* RAC5 role
 * Symbol: func_115768
 * Name: DelayBothPlayersInput
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Optionally sets up a display element, then suppresses input for 16 frames in
 *   each of the two menu slots.
 * Evidence: func_0B8D68 selects each slot and func_0B8920 writes the delay that
 *   func_0B9260 checks before using input.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1169A0
 */
extern void func_094660(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_0293D8(void);
extern int func_0B8D68(int a0);
extern void func_0B8920(int a0);

void func_115768(int a0)
{
    int i;

    if (a0 != 0) {
        func_094660(0, 0x80000000u, 0x26, 0x26, 2, 0);
    }
    func_0293D8();
    i = 0;
    do {
        func_0B8D68(i);
        i++;
        func_0B8920(16);
    } while (i < 2);
}
