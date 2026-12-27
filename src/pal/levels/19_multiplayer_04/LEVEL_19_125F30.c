/* RAC5 role
 * Symbol: func_125F30
 * Name: FadeScoreBoxes
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts down each score timer and fades its box by six per frame when either
 *   competing display is active. Otherwise restores the intensity up to 204.
 * Evidence: DrawTwoScoreBoxes reads D_001BE640. The direction depends on func_0A4410 and
 *   func_0A32F0 independently of the timer.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x127170
 */
extern int D_001BE638[];
extern int D_001BE640[];

int func_0A4410(int idx);
int func_0A32F0(int idx);

void func_125F30(void)
{
    unsigned int i;
    int mx;


    for (i = 0; i < 2; i++) {
        if (D_001BE638[i] != 0) {
            D_001BE638[i] = D_001BE638[i] - 1;
        }
        if (func_0A4410(i) != 0 || func_0A32F0(i) != 0) {
            D_001BE640[i] = D_001BE640[i] - 6;
        } else {
            D_001BE640[i] = D_001BE640[i] + 6;
        }
        mx = 0xCC;
        if (mx < D_001BE640[i]) {
            D_001BE640[i] = mx;
        }
        if (D_001BE640[i] < 0) {
            D_001BE640[i] = 0;
        }
    }
}
