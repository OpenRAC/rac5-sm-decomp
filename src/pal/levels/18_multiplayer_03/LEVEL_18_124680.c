/* RAC5 role
 * Symbol: func_124680
 * Name: FadeScoreBoxes
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts down each score timer and fades its box by six per frame when either
 *   competing display is active. Otherwise restores the intensity up to 204.
 * Evidence: DrawTwoScoreBoxes reads D_001BE948. The direction depends on func_0A3B90 and
 *   func_0A2A70 independently of the timer.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x1258C0
 */
extern int D_001BE940[];
extern int D_001BE948[];

int func_0A3B90(int idx);
int func_0A2A70(int idx);

void func_124680(void)
{
    unsigned int i;
    int mx;


    for (i = 0; i < 2; i++) {
        if (D_001BE940[i] != 0) {
            D_001BE940[i] = D_001BE940[i] - 1;
        }
        if (func_0A3B90(i) != 0 || func_0A2A70(i) != 0) {
            D_001BE948[i] = D_001BE948[i] - 6;
        } else {
            D_001BE948[i] = D_001BE948[i] + 6;
        }
        mx = 0xCC;
        if (mx < D_001BE948[i]) {
            D_001BE948[i] = mx;
        }
        if (D_001BE948[i] < 0) {
            D_001BE948[i] = 0;
        }
    }
}
