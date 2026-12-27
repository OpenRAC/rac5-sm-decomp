/* RAC5 role
 * Symbol: func_09DF68
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_00110B04 gates the exit after
 *   func_021078 updates the movie request.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x09EBF0
 */
extern char D_00110B04[];
extern unsigned int func_0E2118(int a0);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_021078(void);
extern int func_08F6B0(int a);
extern void func_0B0958(int a0);
extern void func_096530(int a0);
extern void func_016950(int a0, int a1);

void func_09DF68(void)
{
    unsigned int r;

    r = func_0E2118(0x1727);
    func_0B0B78(0, (const char *)r, 0, 0);
    func_021078();
    if (*(unsigned char *)D_00110B04 != 0) {
        func_08F6B0(0);
        func_0B0958(0);
        func_096530(0);
        func_016950(4, 0);
    }
}
