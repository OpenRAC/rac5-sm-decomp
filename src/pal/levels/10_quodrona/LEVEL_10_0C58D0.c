/* RAC5 role
 * Symbol: func_0C58D0
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_002093AC gates the exit after
 *   func_026218 updates the movie request.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C6630
 */
extern char D_002093AC[];
extern unsigned int func_130310(int a0);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_026218(void);
extern int func_0B71F8(int index);
extern void func_0D8170(int a0);
extern void func_0BDEC8(int a0);
extern void func_019EA8(int a0, int a1);

void func_0C58D0(void)
{
    unsigned int r;

    r = func_130310(0x1727);
    func_0D8390(0, (const char *)r, 0, 0);
    func_026218();
    if (*(unsigned char *)D_002093AC != 0) {
        func_0B71F8(0);
        func_0D8170(0);
        func_0BDEC8(0);
        func_019EA8(4, 0);
    }
}
