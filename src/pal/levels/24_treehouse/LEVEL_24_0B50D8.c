/* RAC5 role
 * Symbol: func_0B50D8
 * Name: LeavePauseMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Restores the saved game setting, resumes positional and streamed audio and
 *   clears the pause menu state.
 * Evidence: func_021908 receives the value saved by func_0B4EE8. Both sound pause calls
 *   pass zero.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B5D58
 */
extern char D_002F48F0[];
extern char D_00201040[];
extern int D_001CD688;
extern int D_001CD694;
extern unsigned char D_001C5269;
extern void func_0C38E0(int a);
extern void func_021908(char *a, int b);
extern void func_0B5E58(void);
extern void func_0B5D98(void);
extern void SND_PausePositionalSounds(int a) __asm__("SND_PausePositionalSounds__Fb");
extern int SND_PauseAtrac(int a, int b) __asm__("SND_PauseAtrac__Fbi");
extern void func_0B5048(void);
extern void func_17C1A8(int a, int b);
extern int func_1297C8(void);

void func_0B50D8(void)
{
    char *s0;
    int *gp;

    s0 = D_002F48F0;
    if (*(int *)(s0 + 0x10) != 1) {
        func_0C38E0(0x10);
    }
    func_021908(D_00201040, D_001CD688);
    func_0B5E58();
    func_0B5D98();
    SND_PausePositionalSounds(0);
    SND_PauseAtrac(0, -1);
    gp = &D_001CD694;
    *gp = 0;
    func_0B5048();
    *(int *)(s0 + 4) = 0;
    if (D_001C5269 != 0) {
        func_17C1A8(1, 1);
    }
    func_1297C8();
    *(int *)(s0 + 0x58) = 0;
}
