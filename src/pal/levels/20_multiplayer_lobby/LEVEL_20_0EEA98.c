/* RAC5 role
 * Symbol: func_0EEA98
 * Name: StepPlayerFades
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Updates two independent fades. Each rises by six while its countdown remains
 *   active and falls by six starting on the frame it reaches zero.
 * Evidence: The loop decrements D_0011ABD0 before selecting the direction and clamps each
 *   D_0011ABC8 value to 0 through 255.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0EFC70
 */
extern int D_0011ABC8[2];
extern int D_0011ABD0[2];

void func_0EEA98(void)
{
    unsigned int i;
    int *v;
    int value;
    int hi;
    int lo;

    lo = 0;
    for (i = 0; i < 2; i++) {
        if (D_0011ABD0[i] != 0) {
            D_0011ABD0[i]--;
        }
        v = &D_0011ABC8[i];
        if (D_0011ABD0[i] == 0) {
            value = D_0011ABC8[i] - 6;
        } else {
            value = D_0011ABC8[i] + 6;
        }
        *v = value;
        hi = 0xFF;
        if (D_0011ABC8[i] > hi) {
            D_0011ABC8[i] = hi;
        }
        if (D_0011ABC8[i] < lo) {
            D_0011ABC8[i] = 0;
        }
    }
}
