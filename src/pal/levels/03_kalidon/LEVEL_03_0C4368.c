/* RAC5 role
 * Symbol: func_0C4368
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_00218A2C gates the exit after
 *   func_026818 updates the movie request.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C50C8
 */
extern char D_00218A2C[];
extern unsigned int func_130878(int a0);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_026818(void);
extern int func_0B5E08(int index);
extern void func_0D6B18(int a0);
extern void func_0BC960(int a0);
extern void func_01A590(int a0, int a1);

void func_0C4368(void)
{
    unsigned int r;

    r = func_130878(0x1727);
    func_0D6D38(0, (const char *)r, 0, 0);
    func_026818();
    if (*(unsigned char *)D_00218A2C != 0) {
        func_0B5E08(0);
        func_0D6B18(0);
        func_0BC960(0);
        func_01A590(4, 0);
    }
}
