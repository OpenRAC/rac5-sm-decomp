/* RAC5 role
 * Symbol: func_0BCB60
 * Name: LeavePauseMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Restores the saved game setting, resumes positional and streamed audio and
 *   clears the pause menu state.
 * Evidence: func_023390 receives the value saved by func_0BC9A0. Both sound pause calls
 *   pass zero.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0BD840
 */
extern char D_00331E30[];
extern char D_0023E540[];
extern int D_00205A08;
extern int D_00205A14;
extern unsigned char D_001FD5E9;
extern void func_0CB458(int a);
extern void func_023390(char *a, int b);
extern void func_0BD8E0(void);
extern void func_0BD820(void);
extern void SND_PausePositionalSounds(int a) __asm__("SND_PausePositionalSounds__Fb");
extern int SND_PauseAtrac(int a, int b) __asm__("SND_PauseAtrac__Fbi");
extern void func_0BCB00(void);
extern void func_1A7C10(int a, int b);
extern int func_131B48(void);

void func_0BCB60(void)
{
    char *s0;
    int *gp;

    s0 = D_00331E30;
    if (*(int *)(s0 + 0x10) != 1) {
        func_0CB458(0x10);
    }
    func_023390(D_0023E540, D_00205A08);
    func_0BD8E0();
    func_0BD820();
    SND_PausePositionalSounds(0);
    SND_PauseAtrac(0, -1);
    gp = &D_00205A14;
    *gp = 0;
    func_0BCB00();
    *(int *)(s0 + 4) = 0;
    if (D_001FD5E9 != 0) {
        func_1A7C10(1, 1);
    }
    func_131B48();
    *(int *)(s0 + 0x58) = 0;
}
