/* RAC5 role
 * Symbol: func_1590B8
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0A1170 requests help audio. The LANG directory format in D_001D6070
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x15A3D8
 */
extern char D_001BF130[];
extern char D_001D6070[];
extern int D_001A2F64;
extern int D_001BF234;
extern int func_0257B8(void);
extern void func_158F58(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_1590B8(int arg)
{
    char *buf;
    int r;

    r = func_0257B8();
    buf = D_001BF130;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001D6070, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_158F58(0);
    D_001BF234 = D_001A2F64 + 5;
}
