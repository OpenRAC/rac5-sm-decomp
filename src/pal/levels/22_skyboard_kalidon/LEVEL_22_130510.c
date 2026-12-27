/* RAC5 role
 * Symbol: func_130510
 * Name: HoldRaceRestartFade
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Keeps the screen black through the ten-frame restart delay. Advances to the
 *   final fade stage when no time remains.
 * Evidence: RaceController.update runs this in state 7. SetMinigameControllerState gives
 *   the following state 8 a separate 25-frame timer.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x131798
 */
extern int func_0AA7E0(int a0);
extern void func_0945E0(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_0571F8(float f0);
extern void func_12FE00(char *a0, unsigned int a1, unsigned int a2);

void func_130510(char *a0)
{
    char *s0;
    float x;

    s0 = *(char **)(a0 + 0x58);
    func_0AA7E0(22);
    func_0945E0(0, 0xFF000000u, 38, 38, 1, 0);
    if (((unsigned int)*(unsigned char *)(s0 + 0xAC) - 2) < 2) {
        func_0571F8(0.0f);
    }
    x = *(float *)(a0 + 0x70) - 1.0f;
    *(float *)(a0 + 0x70) = x;
    if (x <= 0.0f) {
        func_12FE00(a0, *(unsigned char *)(a0 + 0x45), 8);
    }
}
