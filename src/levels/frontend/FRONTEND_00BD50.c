/* RAC5 role
 * Symbol: func_00BD50
 * Name: HUD_SetScissoring
 * Kind: descriptive
 * Subsystem: Graphics / Clipping
 * Confidence: high
 * Behavior: Sets the clip rectangle for the following drawing. Reduces the
 *   four edges to 16 bits and passes them to func_00BDA8. The fifth argument
 *   is not read.
 * Evidence: func_00BDA8 transforms the rectangle by the active projection
 *   and writes the scissor register of the graphics chip. The same function in
 *   OpenRAC/rac-sac-decomp is named HUD_SetScissoring, with four unsigned
 *   short parameters and one bool.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00BD50; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x00BD50 */
void func_00BDA8(unsigned int, unsigned int, unsigned int, unsigned int);

void func_00BD50(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int unused)
{
    func_00BDA8(a & 0xFFFF, b & 0xFFFF, c & 0xFFFF, d & 0xFFFF);
}
