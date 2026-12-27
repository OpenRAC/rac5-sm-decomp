/* RAC5 role
 * Symbol: func_0C65E0
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_002146AC gates the exit after
 *   func_026F00 updates the movie request.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0C7340
 */
extern char D_002146AC[];
extern unsigned int func_1354B0(int a0);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_026F00(void);
extern int func_0B8080(int a);
extern void func_0D8D90(int a0);
extern void func_0BEBD8(int a0);
extern void func_01AEE8(int a0, int a1);

void func_0C65E0(void)
{
    unsigned int r;

    r = func_1354B0(0x1727);
    func_0D8FB0(0, (const char *)r, 0, 0);
    func_026F00();
    if (*(unsigned char *)D_002146AC != 0) {
        func_0B8080(0);
        func_0D8D90(0);
        func_0BEBD8(0);
        func_01AEE8(4, 0);
    }
}
