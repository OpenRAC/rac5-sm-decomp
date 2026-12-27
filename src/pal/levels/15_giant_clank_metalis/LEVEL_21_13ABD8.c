/* RAC5 role
 * Symbol: func_13ABD8
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_094038 requests help audio. The LANG directory format in D_001731A0
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x13C2D8
 */
extern char D_0015E210[];
extern char D_001731A0[];
extern int D_00148C38;
extern int D_0015E314;
extern int func_022598(void);
extern void func_13AA78(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_13ABD8(int arg)
{
    char *buf;
    int r;

    r = func_022598();
    buf = D_0015E210;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001731A0, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_13AA78(0);
    D_0015E314 = D_00148C38 + 5;
}
