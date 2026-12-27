/* RAC5 role
 * Symbol: func_0A9CC0
 * Name: LeavePauseMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Restores the saved game setting, resumes positional and streamed audio and
 *   clears the pause menu state.
 * Evidence: func_01EAD0 receives the value saved by func_0A9B00. Both sound pause calls
 *   pass zero.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0AA930
 */
extern char D_0027E5F0[];
extern char D_00186D40[];
extern int D_0015BD88;
extern int D_0015BD94;
extern unsigned char D_00153969;
extern void func_0B8560(int a);
extern void func_01EAD0(char *a, int b);
extern void func_0AAA40(void);
extern void func_0AA980(void);
extern void SND_PausePositionalSounds(int a) __asm__("SND_PausePositionalSounds__Fb");
extern int SND_PauseAtrac(int a, int b) __asm__("SND_PauseAtrac__Fbi");
extern void func_0A9C60(void);
extern void func_132218(int a, int b);
extern int func_10B198(void);

void func_0A9CC0(void)
{
    char *s0;
    int *gp;

    s0 = D_0027E5F0;
    if (*(int *)(s0 + 0x10) != 1) {
        func_0B8560(0x10);
    }
    func_01EAD0(D_00186D40, D_0015BD88);
    func_0AAA40();
    func_0AA980();
    SND_PausePositionalSounds(0);
    SND_PauseAtrac(0, -1);
    gp = &D_0015BD94;
    *gp = 0;
    func_0A9C60();
    *(int *)(s0 + 4) = 0;
    if (D_00153969 != 0) {
        func_132218(1, 1);
    }
    func_10B198();
    *(int *)(s0 + 0x58) = 0;
}
