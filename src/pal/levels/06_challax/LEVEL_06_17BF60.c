/* RAC5 role
 * Symbol: func_17BF60
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0AE238 requests help audio. The LANG directory format in D_00210AD8
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x17D3C0
 */
extern char D_001F7410[];
extern char D_00210AD8[];
extern int D_001E2EB8;
extern int D_001F7514;
extern int func_026DC8(void);
extern void func_17BE00(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_17BF60(int arg)
{
    char *buf;
    int r;

    r = func_026DC8();
    buf = D_001F7410;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_00210AD8, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_17BE00(0);
    D_001F7514 = D_001E2EB8 + 5;
}
