/* RAC5 role
 * Symbol: func_17D748
 * Name: HandleRaceDoubleTaps
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Detects a repeat of the same button 5 to 24 frames after its first press.
 *   Button 0x10 restarts the run and 0x40 starts the exit transition.
 * Evidence: UpdateSkyboardRun calls this check. func_17D928 requests restart state 6,
 *   while func_17D710 requests state 5. The detector clears its history after either
 *   action.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x17EB48
 */
extern unsigned int D_001DBE38;
extern int D_001DBE3C;
extern unsigned int D_001DBE40;

extern unsigned int func_07DE48(int a0);
extern void func_17D928(int arg);
extern void func_17D710(void *a0);

void func_17D748(void *a0)
{
    unsigned int pad;

    pad = func_07DE48(0x10);
    if (pad & 0x10) {
        if (D_001DBE3C != 0x10) {
            D_001DBE3C = 0x10;
            D_001DBE38 = D_001DBE40;
        } else if (D_001DBE38 < D_001DBE40 - 4 && D_001DBE40 - 0x19 < D_001DBE38) {
            func_17D928((int)a0);
            D_001DBE38 = 0;
            D_001DBE3C = 0;
        } else {
            D_001DBE38 = D_001DBE40;
        }
    }
    if (pad & 0x40) {
        if (D_001DBE3C != 0x40) {
            D_001DBE3C = 0x40;
            D_001DBE38 = D_001DBE40;
        } else if (D_001DBE38 < D_001DBE40 - 4 && D_001DBE40 - 0x19 < D_001DBE38) {
            func_17D710(a0);
            D_001DBE38 = 0;
            D_001DBE3C = 0;
        } else {
            D_001DBE38 = D_001DBE40;
        }
    }
    D_001DBE40 = D_001DBE40 + 1;
}
