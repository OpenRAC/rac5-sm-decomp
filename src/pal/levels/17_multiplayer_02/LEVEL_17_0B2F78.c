/* RAC5 role
 * Symbol: func_0B2F78
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001A1A24 gates the exit after
 *   func_023D50 updates the movie request.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B3C70
 */
extern char D_001A1A24[];
extern unsigned int func_10E8A8(int a0);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_023D50(void);
extern int func_0A4590(int a);
extern void func_0C5968(int a0);
extern void func_0AB540(int a0);
extern void func_018518(int a0, int a1);

void func_0B2F78(void)
{
    unsigned int r;

    r = func_10E8A8(0x1727);
    func_0C5B88(0, (const char *)r, 0, 0);
    func_023D50();
    if (*(unsigned char *)D_001A1A24 != 0) {
        func_0A4590(0);
        func_0C5968(0);
        func_0AB540(0);
        func_018518(4, 0);
    }
}
