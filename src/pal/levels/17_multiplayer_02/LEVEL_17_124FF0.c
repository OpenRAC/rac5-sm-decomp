/* RAC5 role
 * Symbol: func_124FF0
 * Name: FadeScoreBoxes
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Counts down each score timer and fades its box by six per frame when either
 *   competing display is active. Otherwise restores the intensity up to 204.
 * Evidence: DrawTwoScoreBoxes reads D_001B0AC0. The direction depends on func_0A4078 and
 *   func_0A2F58 independently of the timer.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x126230
 */
extern int D_001B0AB8[];
extern int D_001B0AC0[];

int func_0A4078(int idx);
int func_0A2F58(int idx);

void func_124FF0(void)
{
    unsigned int i;
    int mx;


    for (i = 0; i < 2; i++) {
        if (D_001B0AB8[i] != 0) {
            D_001B0AB8[i] = D_001B0AB8[i] - 1;
        }
        if (func_0A4078(i) != 0 || func_0A2F58(i) != 0) {
            D_001B0AC0[i] = D_001B0AC0[i] - 6;
        } else {
            D_001B0AC0[i] = D_001B0AC0[i] + 6;
        }
        mx = 0xCC;
        if (mx < D_001B0AC0[i]) {
            D_001B0AC0[i] = mx;
        }
        if (D_001B0AC0[i] < 0) {
            D_001B0AC0[i] = 0;
        }
    }
}
