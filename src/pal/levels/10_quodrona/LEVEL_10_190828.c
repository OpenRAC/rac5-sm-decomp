/* RAC5 role
 * Symbol: func_190828
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0B4BD0 requests help audio. The LANG directory format in D_0022C950
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x191CB0
 */
extern char D_00211500[];
extern char D_0022C950[];
extern int D_001FCFB8;
extern int D_00211604;
extern int func_028210(void);
extern void func_1906C8(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_190828(int arg)
{
    char *buf;
    int r;

    r = func_028210();
    buf = D_00211500;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0022C950, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_1906C8(0);
    D_00211604 = D_001FCFB8 + 5;
}
