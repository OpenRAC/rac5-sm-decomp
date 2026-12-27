/* RAC5 role
 * Symbol: func_0B8AC8
 * Name: LeavePauseMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Restores the saved game setting, resumes positional and streamed audio and
 *   clears the pause menu state.
 * Evidence: func_022D20 receives the value saved by func_0B8908. Both sound pause calls
 *   pass zero.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B97A8
 */
extern char D_003101B0[];
extern char D_0021C8C0[];
extern int D_001E6808;
extern int D_001E6814;
extern unsigned char D_001DE3E9;
extern void func_0C72C8(int a);
extern void func_022D20(char *a, int b);
extern void func_0B9840(void);
extern void func_0B9780(void);
extern void SND_PausePositionalSounds(int a) __asm__("SND_PausePositionalSounds__Fb");
extern int SND_PauseAtrac(int a, int b) __asm__("SND_PauseAtrac__Fbi");
extern void func_0B8A68(void);
extern void func_193338(int a, int b);
extern int func_12CC60(void);

void func_0B8AC8(void)
{
    char *s0;
    int *gp;

    s0 = D_003101B0;
    if (*(int *)(s0 + 0x10) != 1) {
        func_0C72C8(0x10);
    }
    func_022D20(D_0021C8C0, D_001E6808);
    func_0B9840();
    func_0B9780();
    SND_PausePositionalSounds(0);
    SND_PauseAtrac(0, -1);
    gp = &D_001E6814;
    *gp = 0;
    func_0B8A68();
    *(int *)(s0 + 4) = 0;
    if (D_001DE3E9 != 0) {
        func_193338(1, 1);
    }
    func_12CC60();
    *(int *)(s0 + 0x58) = 0;
}
