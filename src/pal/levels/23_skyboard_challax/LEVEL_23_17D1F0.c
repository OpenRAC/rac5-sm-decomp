/* RAC5 role
 * Symbol: func_17D1F0
 * Name: HoldRaceRestartFade
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Keeps the screen black through the ten-frame restart delay. Advances to the
 *   final fade stage when no time remains.
 * Evidence: RaceController.update runs this in state 7. SetMinigameControllerState gives
 *   the following state 8 a separate 25-frame timer.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x17E5F0
 */
extern int func_0B30D0(int a0);
extern void func_09CD40(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_05ADA8(float f0);
extern void func_17CAE0(char *a0, unsigned int a1, unsigned int a2);

void func_17D1F0(char *a0)
{
    char *s0;
    float x;

    s0 = *(char **)(a0 + 0x58);
    func_0B30D0(22);
    func_09CD40(0, 0xFF000000u, 38, 38, 1, 0);
    if (((unsigned int)*(unsigned char *)(s0 + 0xAC) - 2) < 2) {
        func_05ADA8(0.0f);
    }
    x = *(float *)(a0 + 0x70) - 1.0f;
    *(float *)(a0 + 0x70) = x;
    if (x <= 0.0f) {
        func_17CAE0(a0, *(unsigned char *)(a0 + 0x45), 8);
    }
}
