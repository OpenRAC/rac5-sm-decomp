/* RAC5 role
 * Symbol: func_0C2B28
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001EF72C gates the exit after
 *   func_025848 updates the movie request.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C3878
 */
extern char D_001EF72C[];
extern unsigned int func_12DE28(int a0);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_025848(void);
extern int func_0B45C8(int a);
extern void func_0D52D8(int a0);
extern void func_0BB120(int a0);
extern void func_019DC0(int a0, int a1);

void func_0C2B28(void)
{
    unsigned int r;

    r = func_12DE28(0x1727);
    func_0D54F8(0, (const char *)r, 0, 0);
    func_025848();
    if (*(unsigned char *)D_001EF72C != 0) {
        func_0B45C8(0);
        func_0D52D8(0);
        func_0BB120(0);
        func_019DC0(4, 0);
    }
}
