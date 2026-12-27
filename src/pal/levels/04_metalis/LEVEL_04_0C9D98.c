/* RAC5 role
 * Symbol: func_0C9D98
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_0021986C gates the exit after
 *   func_0265C8 updates the movie request.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CAAF8
 */
extern char D_0021986C[];
extern unsigned int func_13E930(int a0);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0265C8(void);
extern int func_0BB828(int index);
extern void func_0DC5E0(int a0);
extern void func_0C2390(int a0);
extern void func_01A4A8(int a0, int a1);

void func_0C9D98(void)
{
    unsigned int r;

    r = func_13E930(0x1727);
    func_0DC800(0, (const char *)r, 0, 0);
    func_0265C8();
    if (*(unsigned char *)D_0021986C != 0) {
        func_0BB828(0);
        func_0DC5E0(0);
        func_0C2390(0);
        func_01A4A8(4, 0);
    }
}
