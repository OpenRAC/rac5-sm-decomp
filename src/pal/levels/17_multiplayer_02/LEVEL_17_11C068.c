/* RAC5 role
 * Symbol: func_11C068
 * Name: StepPlayerFades
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Updates two independent fades. Each rises by six while its countdown remains
 *   active and falls by six starting on the frame it reaches zero.
 * Evidence: The loop decrements D_001ABB28 before selecting the direction and clamps each
 *   D_001ABB20 value to 0 through 255.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x11D2A0
 */
extern int D_001ABB20[2];
extern int D_001ABB28[2];

void func_11C068(void)
{
    unsigned int i;
    int *v;
    int value;
    int hi;
    int lo;

    lo = 0;
    for (i = 0; i < 2; i++) {
        if (D_001ABB28[i] != 0) {
            D_001ABB28[i]--;
        }
        v = &D_001ABB20[i];
        if (D_001ABB28[i] == 0) {
            value = D_001ABB20[i] - 6;
        } else {
            value = D_001ABB20[i] + 6;
        }
        *v = value;
        hi = 0xFF;
        if (D_001ABB20[i] > hi) {
            D_001ABB20[i] = hi;
        }
        if (D_001ABB20[i] < lo) {
            D_001ABB20[i] = 0;
        }
    }
}
