/* RAC5 role
 * Symbol: func_0F73D0
 * Name: UpdateHelpCountdown
 * Kind: descriptive
 * Subsystem: Audio / Voice lines
 * Confidence: high
 * Behavior: Refreshes the scene displays with a setting of 75 and decrements the help
 *   timer while positive. Ends the help when time runs out or the stop flag is set.
 * Evidence: UpdateGiantClankScene calls this routine. The timer started by func_0F6088 is
 *   cleared before func_093E00 runs.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F85F8
 */
extern void func_0979C8(int a, int b);
extern void func_0AA660(int a);
extern int func_09C980(int a);
extern void func_0976C0(int a);
extern int func_093E00(void);
extern char D_002A8B58[];
extern unsigned char D_0015596C;

void func_0F73D0(void)
{
    char *base;
    char *g;
    float *t;
    float n;

    func_0979C8(1, 2);
    func_0AA660(16);
    func_09C980(24);
    func_0976C0(75);
    g = D_002A8B58;
    base = g + 0x40000;
    t = (float *)(base + 0x4048);
    if (0.0f < *t) {
        n = *t - 1.0f;
        *t = n;
        if (n <= 0.0f || D_0015596C != 0) {
            *t = 0.0f;
            func_093E00();
        }
    }
}
