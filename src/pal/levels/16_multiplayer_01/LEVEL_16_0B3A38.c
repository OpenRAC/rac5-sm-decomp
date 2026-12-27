/* RAC5 role
 * Symbol: func_0B3A38
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001AE424 gates the exit after
 *   func_0243D0 updates the movie request.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B4730
 */
extern char D_001AE424[];
extern unsigned int func_10F330(int a0);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0243D0(void);
extern int func_0A50B0(int index);
extern void func_0C6428(int a0);
extern void func_0AC000(int a0);
extern void func_018B98(int a0, int a1);

void func_0B3A38(void)
{
    unsigned int r;

    r = func_10F330(0x1727);
    func_0C6648(0, (const char *)r, 0, 0);
    func_0243D0();
    if (*(unsigned char *)D_001AE424 != 0) {
        func_0A50B0(0);
        func_0C6428(0);
        func_0AC000(0);
        func_018B98(4, 0);
    }
}
