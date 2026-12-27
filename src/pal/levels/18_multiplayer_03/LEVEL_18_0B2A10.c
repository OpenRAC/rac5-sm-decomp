/* RAC5 role
 * Symbol: func_0B2A10
 * Name: UpdateMovieDialog
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Displays message 0x1727 without choices and updates the movie request. When
 *   the status byte is set, dismisses the message and requests state four.
 * Evidence: The pause update calls this handler. D_001AF8A4 gates the exit after
 *   func_023A18 updates the movie request.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B3708
 */
extern char D_001AF8A4[];
extern unsigned int func_10DFE0(int a0);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_023A18(void);
extern int func_0A40A8(int a);
extern void func_0C5400(int a0);
extern void func_0AAFD8(int a0);
extern void func_0181E0(int a0, int a1);

void func_0B2A10(void)
{
    unsigned int r;

    r = func_10DFE0(0x1727);
    func_0C5620(0, (const char *)r, 0, 0);
    func_023A18();
    if (*(unsigned char *)D_001AF8A4 != 0) {
        func_0A40A8(0);
        func_0C5400(0);
        func_0AAFD8(0);
        func_0181E0(4, 0);
    }
}
