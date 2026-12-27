/* RAC5 role
 * Symbol: func_15A7B0
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0A2178 requests help audio. The LANG directory format in D_001D5088
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x15BAC8
 */
extern char D_001BDC60[];
extern char D_001D5088[];
extern int D_001A1AE4;
extern int D_001BDD64;
extern int func_026208(void);
extern void func_15A650(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_15A7B0(int arg)
{
    char *buf;
    int r;

    r = func_026208();
    buf = D_001BDC60;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001D5088, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_15A650(0);
    D_001BDD64 = D_001A1AE4 + 5;
}
