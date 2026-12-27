/* RAC5 role
 * Symbol: func_11C6F0
 * Name: StepPlayerFades
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Updates two independent fades. Each rises by six while its countdown remains
 *   active and falls by six starting on the frame it reaches zero.
 * Evidence: The loop decrements D_001B8530 before selecting the direction and clamps each
 *   D_001B8528 value to 0 through 255.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x11D928
 */
extern int D_001B8528[2];
extern int D_001B8530[2];

void func_11C6F0(void)
{
    unsigned int i;
    int *v;
    int value;
    int hi;
    int lo;

    lo = 0;
    for (i = 0; i < 2; i++) {
        if (D_001B8530[i] != 0) {
            D_001B8530[i]--;
        }
        v = &D_001B8528[i];
        if (D_001B8530[i] == 0) {
            value = D_001B8528[i] - 6;
        } else {
            value = D_001B8528[i] + 6;
        }
        *v = value;
        hi = 0xFF;
        if (D_001B8528[i] > hi) {
            D_001B8528[i] = hi;
        }
        if (D_001B8528[i] < lo) {
            D_001B8528[i] = 0;
        }
    }
}
