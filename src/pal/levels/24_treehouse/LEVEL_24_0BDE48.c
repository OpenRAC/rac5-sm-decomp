/* RAC5 role
 * Symbol: func_0BDE48
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001D102C gates the exit after
 *   func_024568 updates the movie request.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BEB48
 */
extern char D_001D102C[];
extern unsigned int func_127FB0(int a0);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_024568(void);
extern int func_0AF8B0(int index);
extern void func_0D0688(int a0);
extern void func_0B6440(int a0);
extern void func_018E18(int a0, int a1);

void func_0BDE48(void)
{
    unsigned int r;

    r = func_127FB0(0x1727);
    func_0D08A8(0, (const char *)r, 0, 0);
    func_024568();
    if (*(unsigned char *)D_001D102C != 0) {
        func_0AF8B0(0);
        func_0D0688(0);
        func_0B6440(0);
        func_018E18(4, 0);
    }
}
