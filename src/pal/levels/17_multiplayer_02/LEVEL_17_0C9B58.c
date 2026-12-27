/* RAC5 role
 * Symbol: func_0C9B58
 * Name: UpdateCardNoticeFade
 * Kind: inferred
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Waits out a delay, looks up 0x1A63 and checks the notice and card status.
 *   Raises or lowers the intensity and advances the phase by 0.3 while visible.
 * Evidence: UpdateOverlayScreens calls this step. The timer selects the fade direction
 *   and func_019760 resets the idle counter at nonzero intensity.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0CA9D8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_001A7CF8;
extern int D_001A7CCC;
extern int D_001A7CD0;
extern int D_001A7CD4;
extern unsigned char D_001A7CD8;
extern unsigned char D_001A7CD9;
extern int D_001A7CDC;
extern float D_001A7CE0;
extern char *D_001D13A8;
extern int func_10E8A8(int id);
extern long long func_0C68E0(int h);
extern int func_10EFF0(int a);
extern int func_10F1D0(int a);
extern void func_0248F0(int a, int b, int c);
extern void func_0C9AF0(void);
extern void func_0C9CC8(int a);
extern void func_019760(void);

void func_0C9B58(void)
{
    int *p;
    int v;

    if (D_001A7CF8 != 0) {
        D_001A7CF8--;
        return;
    }
    if (*(unsigned char *)(D_001D13A8 + 0x15148) == 0) {
        func_0248F0(0x91, 1, 1);
    }
    if (D_001A7CCC == 0) {
        D_001A7CCC = func_10E8A8(0x1A63);
    }
    if (func_0C68E0(D_001A7CCC) != 0 || (func_10EFF0(0) != 0 && func_10F1D0(0) != 0)) {
        func_0C9AF0();
        func_0C9CC8(2);
    }
    if (D_001A7CD0 != 0) {
        D_001A7CD0--;
    }
    p = &D_001A7CD4;
    if (D_001A7CD0 == 0) {
        v = *p - D_001A7CD8;
    } else {
        v = *p + D_001A7CD9;
    }
    *p = v;
    if (D_001A7CDC < D_001A7CD4) {
        D_001A7CD4 = D_001A7CDC;
    }
    if (D_001A7CD4 < 0) {
        D_001A7CD4 = 0;
    }
    if (D_001A7CD4 != 0) {
        func_019760();
        D_001A7CE0 = D_001A7CE0 + (0.25f * STEP);
    }
}
