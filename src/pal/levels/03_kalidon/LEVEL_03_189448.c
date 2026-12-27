/* RAC5 role
 * Symbol: func_189448
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0B37E0 requests help audio. The LANG directory format in D_0023C268
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x18A8B8
 */
extern char D_00220ED0[];
extern char D_0023C268[];
extern int D_0020C638;
extern int D_00220FD4;
extern int func_0287D8(void);
extern void func_1892E8(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_189448(int arg)
{
    char *buf;
    int r;

    r = func_0287D8();
    buf = D_00220ED0;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0023C268, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_1892E8(0);
    D_00220FD4 = D_0020C638 + 5;
}
