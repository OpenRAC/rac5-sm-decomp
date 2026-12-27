/* RAC5 role
 * Symbol: func_0EB660
 * Name: UpdateResultsTimeout
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Delays both players' menu input and sets the time step to zero or 1/25
 *   second. Leaves the results screen on confirmation or after about three minutes.
 * Evidence: func_0EE688 clears D_0011ABB8. Button 0x4000 or a count above roughly 4500
 *   requests state 20 through func_0169D0.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0EC838
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_0A3D58(unsigned int value);
extern void func_0A3910(int a);
extern int func_095BA0(void);
extern void func_0E6040(float a);
extern unsigned int func_067228(int value);
extern int func_08F6B0(int a);
extern int func_0169D0(int a, int b);
extern int D_0011ABB8;
extern char D_000FD58C;

void func_0EB660(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_0A3D58(i);
        func_0A3910(16);
    }
    if (func_095BA0()) {
        func_0E6040((1.0f / 25.0f));
    } else {
        func_0E6040(0.0f);
    }
    if ((func_067228(0x6B10) & 0x4000) || (float)(++D_0011ABB8) > (5400.1074f / STEP)) {
        func_08F6B0(1);
        D_000FD58C = 0;
        func_0169D0(20, 1);
    }
}
