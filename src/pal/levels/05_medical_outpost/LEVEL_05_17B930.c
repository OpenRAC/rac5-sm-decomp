/* RAC5 role
 * Symbol: func_17B930
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0B1FB8 requests help audio. The LANG directory format in D_002102E8
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x17CD88
 */
extern char D_001F7540[];
extern char D_002102E8[];
extern int D_001E3338;
extern int D_001F7644;
extern int func_027658(void);
extern void func_17B7D0(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_17B930(int arg)
{
    char *buf;
    int r;

    r = func_027658();
    buf = D_001F7540;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_002102E8, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_17B7D0(0);
    D_001F7644 = D_001E3338 + 5;
}
