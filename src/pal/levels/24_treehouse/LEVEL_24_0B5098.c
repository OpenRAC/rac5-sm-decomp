/* RAC5 role
 * Symbol: func_0B5098
 * Name: PAUSEMODE_RefreshNoFadeOverlayForever
 * Kind: descriptive
 * Subsystem: Interface / Pause mode
 * Confidence: medium
 * Behavior: Keeps the pause overlay from fading: it stores the largest time
 *   together with the mode 3. The argument is not read.
 * Evidence: func_0B50C0 stores the two values in two globals.
 *   LEVEL_04:0x198FF8, the micro bot mode, passes 1. The same function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_RefreshNoFadeOverlayForever and
 *   has one unsigned parameter.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B5D18
 */

/* LEVEL_24.REL:0x0B5D18 */
extern void func_0B50C0(unsigned int, int);

void func_0B5098(int unused)
{
    func_0B50C0(0xffffffffu, 2);
}
