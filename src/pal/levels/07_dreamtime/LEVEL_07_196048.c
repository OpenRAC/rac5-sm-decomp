/* RAC5 role
 * Symbol: func_196048
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0B5A58 requests help audio. The LANG directory format in D_00238570
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1974A8
 */
extern char D_0021CE28[];
extern char D_00238570[];
extern int D_002082B8;
extern int D_0021CF2C;
extern int func_028D20(void);
extern void func_195EE8(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_196048(int arg)
{
    char *buf;
    int r;

    r = func_028D20();
    buf = D_0021CE28;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_00238570, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_195EE8(0);
    D_0021CF2C = D_002082B8 + 5;
}
