/* RAC5 role
 * Symbol: func_0F76C8
 * Name: FadeScoreBoxes
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts down each score timer and fades its box by six per frame when either
 *   competing display is active. Otherwise restores the intensity up to 204.
 * Evidence: DrawTwoScoreBoxes reads D_0011FB68. The direction depends on func_08F210 and
 *   func_08E158 independently of the timer.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F88A8
 */
extern int D_0011FB60[];
extern int D_0011FB68[];

int func_08F210(int idx);
int func_08E158(int idx);

void func_0F76C8(void)
{
    unsigned int i;
    int mx;


    for (i = 0; i < 2; i++) {
        if (D_0011FB60[i] != 0) {
            D_0011FB60[i] = D_0011FB60[i] - 1;
        }
        if (func_08F210(i) != 0 || func_08E158(i) != 0) {
            D_0011FB68[i] = D_0011FB68[i] - 6;
        } else {
            D_0011FB68[i] = D_0011FB68[i] + 6;
        }
        mx = 0xCC;
        if (mx < D_0011FB68[i]) {
            D_0011FB68[i] = mx;
        }
        if (D_0011FB68[i] < 0) {
            D_0011FB68[i] = 0;
        }
    }
}
