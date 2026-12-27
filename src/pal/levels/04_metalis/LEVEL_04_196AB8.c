/* RAC5 role
 * Symbol: func_196AB8
 * Name: ScheduleLocalizedAudio
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: high
 * Behavior: Builds a localized track path, using language zero for indices of seven or
 *   more. If the track is not playing, stops the active instance and sets a deadline
 *   five ticks ahead.
 * Evidence: func_0B90E8 requests help audio. The LANG directory format in D_0023CE78
 *   combines a two-digit language with the supplied name before SND_IsATRACPlaying.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x197EE8
 */
extern char D_00221CF8[];
extern char D_0023CE78[];
extern int D_0020D138;
extern int D_00221DFC;
extern int func_028488(void);
extern void func_196958(int a);
extern int sprintf(char *s, const char *f, ...);
extern int SND_IsATRACPlaying(const char *name, int *p) __asm__("SND_IsATRACPlaying__FPCcPi");

void func_196AB8(int arg)
{
    char *buf;
    int r;

    r = func_028488();
    buf = D_00221CF8;
    if (r >= 7) {
        r = 0;
    }
    sprintf(buf, D_0023CE78, r, arg);
    if (SND_IsATRACPlaying(buf, 0) != 0) {
        return;
    }
    func_196958(0);
    D_00221DFC = D_0020D138 + 5;
}
