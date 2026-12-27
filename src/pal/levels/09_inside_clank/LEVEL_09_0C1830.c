/* RAC5 role
 * Symbol: func_0C1830
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001EA1AC gates the exit after
 *   func_025BA8 updates the movie request.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C2590
 */
extern char D_001EA1AC[];
extern unsigned int func_12B448(int a0);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_025BA8(void);
extern int func_0B32D0(int index);
extern void func_0D3FE0(int a0);
extern void func_0B9E28(int a0);
extern void func_019C18(int a0, int a1);

void func_0C1830(void)
{
    unsigned int r;

    r = func_12B448(0x1727);
    func_0D4200(0, (const char *)r, 0, 0);
    func_025BA8();
    if (*(unsigned char *)D_001EA1AC != 0) {
        func_0B32D0(0);
        func_0D3FE0(0);
        func_0B9E28(0);
        func_019C18(4, 0);
    }
}
