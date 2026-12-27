/* RAC5 role
 * Symbol: func_1A5DC8
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0BA308 requests help audio. The LANG directory format in D_0023B788
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1A7268
 */
extern char D_0021D648[];
extern char D_0023B788[];
extern int D_00208C38;
extern int D_0021D74C;
extern int func_0291A8(void);
extern void func_1A5C68(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_1A5DC8(int arg)
{
    char *buf;
    int r;

    r = func_0291A8();
    buf = D_0021D648;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0023B788, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_1A5C68(0);
    D_0021D74C = D_00208C38 + 5;
}
