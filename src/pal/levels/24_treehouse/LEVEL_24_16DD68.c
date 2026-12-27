/* RAC5 role
 * Symbol: func_16DD68
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0AD270 requests help audio. The LANG directory format in D_001F10E8
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x16F150
 */
extern char D_001D9580[];
extern char D_001F10E8[];
extern int D_001C4C38;
extern int D_001D9684;
extern int func_025F20(void);
extern void func_16DC08(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_16DD68(int arg)
{
    char *buf;
    int r;

    r = func_025F20();
    buf = D_001D9580;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001F10E8, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_16DC08(0);
    D_001D9684 = D_001C4C38 + 5;
}
