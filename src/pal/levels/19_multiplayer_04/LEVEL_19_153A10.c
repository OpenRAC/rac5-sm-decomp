/* RAC5 role
 * Symbol: func_153A10
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0A19F0 requests help audio. The LANG directory format in D_001D56C0
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x154D48
 */
extern char D_001BEE50[];
extern char D_001D56C0[];
extern int D_001A2C64;
extern int D_001BEF54;
extern int func_025DB0(void);
extern void func_1538B0(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_153A10(int arg)
{
    char *buf;
    int r;

    r = func_025DB0();
    buf = D_001BEE50;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001D56C0, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_1538B0(0);
    D_001BEF54 = D_001A2C64 + 5;
}
