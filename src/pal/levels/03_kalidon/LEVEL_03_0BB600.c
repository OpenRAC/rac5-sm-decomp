/* RAC5 role
 * Symbol: func_0BB600
 * Name: LeavePauseMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Restores the saved game setting, resumes positional and streamed audio and
 *   clears the pause menu state.
 * Evidence: func_0238F8 receives the value saved by func_0BB440. Both sound pause calls
 *   pass zero.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0BC2E0
 */
extern char D_003438B0[];
extern char D_0024FFC0[];
extern int D_00215088;
extern int D_00215094;
extern unsigned char D_0020CC69;
extern void func_0C9E00(int a);
extern void func_0238F8(char *a, int b);
extern void func_0BC378(void);
extern void func_0BC2B8(void);
extern void SND_PausePositionalSounds(int a) __asm__("SND_PausePositionalSounds__Fb");
extern int SND_PauseAtrac(int a, int b) __asm__("SND_PauseAtrac__Fbi");
extern void func_0BB5A0(void);
extern void func_1B0C10(int a, int b);
extern int func_132090(void);

void func_0BB600(void)
{
    char *s0;
    int *gp;

    s0 = D_003438B0;
    if (*(int *)(s0 + 0x10) != 1) {
        func_0C9E00(0x10);
    }
    func_0238F8(D_0024FFC0, D_00215088);
    func_0BC378();
    func_0BC2B8();
    SND_PausePositionalSounds(0);
    SND_PauseAtrac(0, -1);
    gp = &D_00215094;
    *gp = 0;
    func_0BB5A0();
    *(int *)(s0 + 4) = 0;
    if (D_0020CC69 != 0) {
        func_1B0C10(1, 1);
    }
    func_132090();
    *(int *)(s0 + 0x58) = 0;
}
