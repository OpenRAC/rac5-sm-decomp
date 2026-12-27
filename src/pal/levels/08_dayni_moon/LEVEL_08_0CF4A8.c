/* RAC5 role
 * Symbol: func_0CF4A8
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_0024926C gates the exit after
 *   func_0271C8 updates the movie request.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D0208
 */
extern char D_0024926C[];
extern unsigned int func_1439E8(int a0);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0271C8(void);
extern int func_0C0F10(int a);
extern void func_0E1CF0(int a0);
extern void func_0C7AA0(int a0);
extern void func_01B1A0(int a0, int a1);

void func_0CF4A8(void)
{
    unsigned int r;

    r = func_1439E8(0x1727);
    func_0E1F10(0, (const char *)r, 0, 0);
    func_0271C8();
    if (*(unsigned char *)D_0024926C != 0) {
        func_0C0F10(0);
        func_0E1CF0(0);
        func_0C7AA0(0);
        func_01B1A0(4, 0);
    }
}
