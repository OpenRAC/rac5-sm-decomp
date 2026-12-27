/* RAC5 role
 * Symbol: func_0CAE90
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_0021536C gates the exit after
 *   func_027210 updates the movie request.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CBBF0
 */
extern char D_0021536C[];
extern unsigned int func_138860(int a0);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_027210(void);
extern int func_0BC930(int index);
extern void func_0DD6C0(int a0);
extern void func_0C3488(int a0);
extern void func_01B188(int a0, int a1);

void func_0CAE90(void)
{
    unsigned int r;

    r = func_138860(0x1727);
    func_0DD8E0(0, (const char *)r, 0, 0);
    func_027210();
    if (*(unsigned char *)D_0021536C != 0) {
        func_0BC930(0);
        func_0DD6C0(0);
        func_0C3488(0);
        func_01B188(4, 0);
    }
}
