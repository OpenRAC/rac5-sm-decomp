/* RAC5 role
 * Symbol: func_0B4B48
 * Name: UpdateCardNoticeFade
 * Kind: inferred
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Waits out a delay, looks up 0x1A63 and checks the notice and card status.
 *   Raises or lowers the intensity and advances the phase by 0.3 while visible.
 * Evidence: UpdateOverlayScreens calls this step. The timer selects the fade direction
 *   and func_017B98 resets the idle counter at nonzero intensity.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0B5958
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_00116DD8;
extern int D_00116DAC;
extern int D_00116DB0;
extern int D_00116DB4;
extern unsigned char D_00116DB8;
extern unsigned char D_00116DB9;
extern int D_00116DBC;
extern float D_00116DC0;
extern char *D_00137A28;
extern int func_0E2118(int id);
extern long long func_0B18D0(int h);
extern int func_0E2860(int a);
extern int func_0E2A40(int a);
extern void func_021AE8(int a, int b, int c);
extern void func_0B4AE0(void);
extern void func_0B4CB8(int a);
extern void func_017B98(void);

void func_0B4B48(void)
{
    int *p;
    int v;

    if (D_00116DD8 != 0) {
        D_00116DD8--;
        return;
    }
    if (*(unsigned char *)(D_00137A28 + 0x15148) == 0) {
        func_021AE8(0x91, 1, 1);
    }
    if (D_00116DAC == 0) {
        D_00116DAC = func_0E2118(0x1A63);
    }
    if (func_0B18D0(D_00116DAC) != 0 || (func_0E2860(0) != 0 && func_0E2A40(0) != 0)) {
        func_0B4AE0();
        func_0B4CB8(2);
    }
    if (D_00116DB0 != 0) {
        D_00116DB0--;
    }
    p = &D_00116DB4;
    if (D_00116DB0 == 0) {
        v = *p - D_00116DB8;
    } else {
        v = *p + D_00116DB9;
    }
    *p = v;
    if (D_00116DBC < D_00116DB4) {
        D_00116DB4 = D_00116DBC;
    }
    if (D_00116DB4 < 0) {
        D_00116DB4 = 0;
    }
    if (D_00116DB4 != 0) {
        func_017B98();
        D_00116DC0 = D_00116DC0 + (0.25f * STEP);
    }
}
