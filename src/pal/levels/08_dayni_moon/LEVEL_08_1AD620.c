/* RAC5 role
 * Symbol: func_1AD620
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0BE7D0 requests help audio. The LANG directory format in D_0026F150
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1AEAB8
 */
extern char D_00251AA8[];
extern char D_0026F150[];
extern int D_0023CB38;
extern int D_00251BAC;
extern int func_028F58(void);
extern void func_1AD4C0(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_1AD620(int arg)
{
    char *buf;
    int r;

    r = func_028F58();
    buf = D_00251AA8;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0026F150, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_1AD4C0(0);
    D_00251BAC = D_0023CB38 + 5;
}
