/* RAC5 role
 * Symbol: func_0E8908
 * Name: DelayBothPlayersInput
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Optionally sets up a display element, then suppresses input for 16 frames in
 *   each of the two menu slots.
 * Evidence: func_0A3D58 selects each slot and func_0A3910 writes the delay that
 *   func_0A4250 checks before using input.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0E9AE0
 */
extern void func_07F860(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_026560(void);
extern int func_0A3D58(int a0);
extern void func_0A3910(int a0);

void func_0E8908(int a0)
{
    int i;

    if (a0 != 0) {
        func_07F860(0, 0x80000000u, 0x26, 0x26, 2, 0);
    }
    func_026560();
    i = 0;
    do {
        func_0A3D58(i);
        i++;
        func_0A3910(16);
    } while (i < 2);
}
