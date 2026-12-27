/* RAC5 role
 * Symbol: func_0C4580
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_002003AC gates the exit after
 *   func_026938 updates the movie request.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C52E0
 */
extern char D_002003AC[];
extern unsigned int func_1324B0(int a0);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_026938(void);
extern int func_0B6020(int index);
extern void func_0D6D30(int a0);
extern void func_0BCB78(int a0);
extern void func_01A828(int a0, int a1);

void func_0C4580(void)
{
    unsigned int r;

    r = func_1324B0(0x1727);
    func_0D6F50(0, (const char *)r, 0, 0);
    func_026938();
    if (*(unsigned char *)D_002003AC != 0) {
        func_0B6020(0);
        func_0D6D30(0);
        func_0BCB78(0);
        func_01A828(4, 0);
    }
}
