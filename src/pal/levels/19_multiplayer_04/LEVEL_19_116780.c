/* RAC5 role
 * Symbol: func_116780
 * Name: DelayBothPlayersInput
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Optionally sets up a display element, then suppresses input for 16 frames in
 *   each of the two menu slots.
 * Evidence: func_0B9100 selects each slot and func_0B8CB8 writes the delay that
 *   func_0B95F8 checks before using input.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1179B8
 */
extern void func_0949F8(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_029800(void);
extern int func_0B9100(int a0);
extern void func_0B8CB8(int a0);

void func_116780(int a0)
{
    int i;

    if (a0 != 0) {
        func_0949F8(0, 0x80000000u, 0x26, 0x26, 2, 0);
    }
    func_029800();
    i = 0;
    do {
        func_0B9100(i);
        i++;
        func_0B8CB8(16);
    } while (i < 2);
}
