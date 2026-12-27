/* RAC5 role
 * Symbol: func_12B3F8
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0A2078 requests help audio. The LANG directory format in D_0017AF78
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x12C678
 */
extern char D_00166730[];
extern char D_0017AF78[];
extern int D_00153338;
extern int D_00166834;
extern int func_022F78(void);
extern void func_12B298(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_12B3F8(int arg)
{
    char *buf;
    int r;

    r = func_022F78();
    buf = D_00166730;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0017AF78, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_12B298(0);
    D_00166834 = D_00153338 + 5;
}
