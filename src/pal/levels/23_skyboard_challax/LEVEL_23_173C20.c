/* RAC5 role
 * Symbol: func_173C20
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0AA7D8 requests help audio. The LANG directory format in D_001F3C58
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x174FF8
 */
extern char D_001DBB28[];
extern char D_001F3C58[];
extern int D_001C73B8;
extern int D_001DBC2C;
extern int func_026550(void);
extern void func_173AC0(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_173C20(int arg)
{
    char *buf;
    int r;

    r = func_026550();
    buf = D_001DBB28;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_001F3C58, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_173AC0(0);
    D_001DBC2C = D_001C73B8 + 5;
}
