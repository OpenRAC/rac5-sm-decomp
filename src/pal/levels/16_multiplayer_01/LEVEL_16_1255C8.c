/* RAC5 role
 * Symbol: func_1255C8
 * Name: FadeScoreBoxes
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts down each score timer and fades its box by six per frame when either
 *   competing display is active. Otherwise restores the intensity up to 204.
 * Evidence: DrawTwoScoreBoxes reads D_001BD4C8. The direction depends on func_0A4B98 and
 *   func_0A3A78 independently of the timer.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x126808
 */
extern int D_001BD4C0[];
extern int D_001BD4C8[];

int func_0A4B98(int idx);
int func_0A3A78(int idx);

void func_1255C8(void)
{
    unsigned int i;
    int mx;


    for (i = 0; i < 2; i++) {
        if (D_001BD4C0[i] != 0) {
            D_001BD4C0[i] = D_001BD4C0[i] - 1;
        }
        if (func_0A4B98(i) != 0 || func_0A3A78(i) != 0) {
            D_001BD4C8[i] = D_001BD4C8[i] - 6;
        } else {
            D_001BD4C8[i] = D_001BD4C8[i] + 6;
        }
        mx = 0xCC;
        if (mx < D_001BD4C8[i]) {
            D_001BD4C8[i] = mx;
        }
        if (D_001BD4C8[i] < 0) {
            D_001BD4C8[i] = 0;
        }
    }
}
