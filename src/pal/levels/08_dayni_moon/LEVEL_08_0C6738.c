/* RAC5 role
 * Symbol: func_0C6738
 * Name: LeavePauseMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Restores the saved game setting, resumes positional and streamed audio and
 *   clears the pause menu state.
 * Evidence: func_0242A8 receives the value saved by func_0C6548. Both sound pause calls
 *   pass zero.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C7418
 */
extern char D_00377CB0[];
extern char D_002843D0[];
extern int D_002458C8;
extern int D_002458D4;
extern unsigned char D_0023D4A9;
extern void func_0D4F40(int a);
extern void func_0242A8(char *a, int b);
extern void func_0C74B8(void);
extern void func_0C73F8(void);
extern void SND_PausePositionalSounds(int a) __asm__("SND_PausePositionalSounds__Fb");
extern int SND_PauseAtrac(int a, int b) __asm__("SND_PauseAtrac__Fbi");
extern void func_0C66A8(void);
extern void func_1D01C0(int a, int b);
extern int func_145200(void);

void func_0C6738(void)
{
    char *s0;
    int *gp;

    s0 = D_00377CB0;
    if (*(int *)(s0 + 0x10) != 1) {
        func_0D4F40(0x10);
    }
    func_0242A8(D_002843D0, D_002458C8);
    func_0C74B8();
    func_0C73F8();
    SND_PausePositionalSounds(0);
    SND_PauseAtrac(0, -1);
    gp = &D_002458D4;
    *gp = 0;
    func_0C66A8();
    *(int *)(s0 + 4) = 0;
    if (D_0023D4A9 != 0) {
        func_1D01C0(1, 1);
    }
    func_145200();
    *(int *)(s0 + 0x58) = 0;
}
