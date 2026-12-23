/* RAC5 role
 * Symbol: func_0C0FE8
 * Name: PAUSEMODE_RefreshNoFadeOverlayForever
 * Kind: descriptive
 * Subsystem: Interface / Pause mode
 * Confidence: medium
 * Behavior: Keeps the pause overlay from fading: it stores the largest time
 *   together with the mode 3. The argument is not read.
 * Evidence: func_0C1010 stores the two values in two globals.
 *   LEVEL_04:0x198FF8, the micro bot mode, passes 1. The same function in
 *   OpenRAC/rac-sac-decomp is named PAUSEMODE_RefreshNoFadeOverlayForever and
 *   has one unsigned parameter.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C0FE8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C0FE8 */
extern void func_0C1010(unsigned int, int);

void func_0C0FE8(int unused)
{
    func_0C1010(0xffffffffu, 3);
}
