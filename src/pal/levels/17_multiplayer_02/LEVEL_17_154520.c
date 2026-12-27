/* RAC5 role
 * Symbol: func_154520
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0A1658 requests help audio. The LANG directory format in D_001C7710
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x155878
 */
extern char D_001B1278[];
extern char D_001C7710[];
extern int D_001950E4;
extern int D_001B137C;
extern int func_025B88(void);
extern void func_1543C0(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_154520(int arg)
{
    char *buf;
    int r;

    r = func_025B88();
    buf = D_001B1278;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001C7710, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_1543C0(0);
    D_001B137C = D_001950E4 + 5;
}
