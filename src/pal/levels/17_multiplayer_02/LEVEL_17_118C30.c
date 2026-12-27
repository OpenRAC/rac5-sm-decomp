/* RAC5 role
 * Symbol: func_118C30
 * Name: UpdateResultsTimeout
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Delays both players' menu input and sets the time step to zero or 1/25
 *   second. Leaves the results screen on confirmation or after about three minutes.
 * Evidence: func_11BC58 clears D_001ABB10. Button 0x4000 or a count above roughly 4500
 *   requests state 20 through func_018598.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x119E68
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int func_0B8D68(unsigned int value);
extern void func_0B8920(int a);
extern int func_0AABB0(void);
extern void func_112C60(float a);
extern unsigned int func_07A030(int value);
extern int func_0A4590(int a);
extern int func_018598(int a, int b);
extern int D_001ABB10;
extern char D_0018E4A4;

void func_118C30(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        func_0B8D68(i);
        func_0B8920(16);
    }
    if (func_0AABB0()) {
        func_112C60((1.0f / 25.0f));
    } else {
        func_112C60(0.0f);
    }
    if ((func_07A030(0x6B10) & 0x4000) || (float)(++D_001ABB10) > (5400.1074f / STEP)) {
        func_0A4590(1);
        D_0018E4A4 = 0;
        func_018598(20, 1);
    }
}
