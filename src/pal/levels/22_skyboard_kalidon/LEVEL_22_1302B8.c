/* RAC5 role
 * Symbol: func_1302B8
 * Name: ResumeRaceAfterFade
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Holds the black overlay for the last 25 frames of the transition and resumes
 *   the saved race state when the timer reaches exactly zero.
 * Evidence: RaceController.update dispatches state 8 here. The destination at 0xAC also
 *   selects whether func_0571F8 resets its value for states 2 and 3.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x131540
 */
extern int func_0AA7E0(int a0);
extern void func_0945E0(int a0, unsigned int a1, int a2, int a3, int a4, int a5);
extern void func_0571F8(float f0);
extern void func_12FE00(char *a0, unsigned int a1, unsigned int a2);

void func_1302B8(char *a0)
{
    char *s1;
    float x;

    s1 = *(char **)(a0 + 0x58);
    func_0AA7E0(22);
    func_0945E0(0, 0xFF000000u, 38, 38, 25, 0);
    if (((unsigned int)*(unsigned char *)(s1 + 0xAC) - 2) < 2) {
        func_0571F8(0.0f);
    }
    x = *(float *)(a0 + 0x70) - 1.0f;
    *(float *)(a0 + 0x70) = x;
    if (x == 0.0f) {
        func_12FE00(a0, *(unsigned char *)(a0 + 0x45), *(unsigned char *)(s1 + 0xAC));
    }
}
