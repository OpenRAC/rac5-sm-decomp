/* RAC5 role
 * Symbol: func_0BEE80
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001EF2AC gates the exit after
 *   func_024FB8 updates the movie request.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0BFBD0
 */
extern char D_001EF2AC[];
extern unsigned int func_128B80(int a0);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_024FB8(void);
extern int func_0B0848(int a);
extern void func_0D1630(int a0);
extern void func_0B7478(int a0);
extern void func_019028(int a0, int a1);

void func_0BEE80(void)
{
    unsigned int r;

    r = func_128B80(0x1727);
    func_0D1850(0, (const char *)r, 0, 0);
    func_024FB8();
    if (*(unsigned char *)D_001EF2AC != 0) {
        func_0B0848(0);
        func_0D1630(0);
        func_0B7478(0);
        func_019028(4, 0);
    }
}
