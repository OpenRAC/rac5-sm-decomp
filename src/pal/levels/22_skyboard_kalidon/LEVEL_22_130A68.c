/* RAC5 role
 * Symbol: func_130A68
 * Name: HandleRaceDoubleTaps
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Detects a repeat of the same button 5 to 24 frames after its first press.
 *   Button 0x10 restarts the run and 0x40 starts the exit transition.
 * Evidence: UpdateSkyboardRun calls this check. func_130C48 requests restart state 6,
 *   while func_130A30 requests state 5. The detector clears its history after either
 *   action.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x131CF0
 */
extern unsigned int D_001668B8;
extern int D_001668BC;
extern unsigned int D_001668C0;

extern unsigned int func_0793A0(int a0);
extern void func_130C48(int arg);
extern void func_130A30(void *a0);

void func_130A68(void *a0)
{
    unsigned int pad;

    pad = func_0793A0(0x10);
    if (pad & 0x10) {
        if (D_001668BC != 0x10) {
            D_001668BC = 0x10;
            D_001668B8 = D_001668C0;
        } else if (D_001668B8 < D_001668C0 - 4 && D_001668C0 - 0x19 < D_001668B8) {
            func_130C48((int)a0);
            D_001668B8 = 0;
            D_001668BC = 0;
        } else {
            D_001668B8 = D_001668C0;
        }
    }
    if (pad & 0x40) {
        if (D_001668BC != 0x40) {
            D_001668BC = 0x40;
            D_001668B8 = D_001668C0;
        } else if (D_001668B8 < D_001668C0 - 4 && D_001668C0 - 0x19 < D_001668B8) {
            func_130A30(a0);
            D_001668B8 = 0;
            D_001668BC = 0;
        } else {
            D_001668B8 = D_001668C0;
        }
    }
    D_001668C0 = D_001668C0 + 1;
}
