/* RAC5 role
 * Symbol: func_1192B8
 * Name: UpdateResultsTimeout
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Delays both players' menu input and sets the time step to zero or 1/25
 *   second. Leaves the results screen on confirmation or after about three minutes.
 * Evidence: func_11C2E0 clears D_001B8518. Button 0x4000 or a count above roughly 4500
 *   requests state 20 through func_018C18.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x11A4F0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_0B9828(unsigned int value);
extern void func_0B93E0(int a);
extern int func_0AB670(void);
extern void func_1134D0(float a);
extern unsigned int func_0795B8(int value);
extern int func_0A50B0(int a);
extern int func_018C18(int a, int b);
extern int D_001B8518;
extern char D_0019AEA4;

void func_1192B8(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_0B9828(i);
        func_0B93E0(16);
    }
    if (func_0AB670()) {
        func_1134D0((1.0f / 25.0f));
    } else {
        func_1134D0(0.0f);
    }
    if ((func_0795B8(0x6B10) & 0x4000) || (float)(++D_001B8518) > (5400.1074f / STEP)) {
        func_0A50B0(1);
        D_0019AEA4 = 0;
        func_018C18(20, 1);
    }
}
