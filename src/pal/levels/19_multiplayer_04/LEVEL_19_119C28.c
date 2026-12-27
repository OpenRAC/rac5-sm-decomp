/* RAC5 role
 * Symbol: func_119C28
 * Name: UpdateResultsTimeout
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Delays both players' menu input and sets the time step to zero or 1/25
 *   second. Leaves the results screen on confirmation or after about three minutes.
 * Evidence: func_11CC50 clears D_001B9690. Button 0x4000 or a count above roughly 4500
 *   requests state 20 through func_018918.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11AE60
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_0B9100(unsigned int value);
extern void func_0B8CB8(int a);
extern int func_0AAF48(void);
extern void func_113C78(float a);
extern unsigned int func_079AA0(int value);
extern int func_0A4928(int a);
extern int func_018918(int a, int b);
extern int D_001B9690;
extern char D_0019C024;

void func_119C28(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_0B9100(i);
        func_0B8CB8(16);
    }
    if (func_0AAF48()) {
        func_113C78((1.0f / 25.0f));
    } else {
        func_113C78(0.0f);
    }
    if ((func_079AA0(0x6B10) & 0x4000) || (float)(++D_001B9690) > (5400.1074f / STEP)) {
        func_0A4928(1);
        D_0019C024 = 0;
        func_018918(20, 1);
    }
}
