/* RAC5 role
 * Symbol: func_17C8E8
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0B0CA8 requests help audio. The LANG directory format in D_0020B898
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x17DD40
 */
extern char D_001F2308[];
extern char D_0020B898[];
extern int D_001DDDB8;
extern int D_001F240C;
extern int func_027848(void);
extern void func_17C788(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_17C8E8(int arg)
{
    char *buf;
    int r;

    r = func_027848();
    buf = D_001F2308;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0020B898, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_17C788(0);
    D_001F240C = D_001DDDB8 + 5;
}
