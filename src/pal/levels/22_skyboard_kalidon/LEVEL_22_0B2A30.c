/* RAC5 role
 * Symbol: func_0B2A30
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_0015F72C gates the exit after
 *   func_0215C8 updates the movie request.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B3720
 */
extern char D_0015F72C[];
extern unsigned int func_109980(int a0);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0215C8(void);
extern int func_0A4570(int index);
extern void func_0C5270(int a0);
extern void func_0AB028(int a0);
extern void func_016E40(int a0, int a1);

void func_0B2A30(void)
{
    unsigned int r;

    r = func_109980(0x1727);
    func_0C5490(0, (const char *)r, 0, 0);
    func_0215C8();
    if (*(unsigned char *)D_0015F72C != 0) {
        func_0A4570(0);
        func_0C5270(0);
        func_0AB028(0);
        func_016E40(4, 0);
    }
}
