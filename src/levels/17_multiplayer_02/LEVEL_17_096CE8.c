/* RAC5 role
 * Symbol: func_096CE8
 * Name: HUD_SetScissoring
 * Kind: descriptive
 * Subsystem: Graphics / Clipping
 * Confidence: high
 * Behavior: Sets the clip rectangle for the following drawing. Reduces the
 *   four edges to 16 bits and passes them to func_096D40. The fifth argument
 *   is not read.
 * Evidence: func_096D40 transforms the rectangle by the active projection
 *   and writes the scissor register of the graphics chip. The same function in
 *   OpenRAC/rac-sac-decomp is named HUD_SetScissoring, with four unsigned
 *   short parameters and one bool.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x096CE8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x096CE8 */
void func_096D40(unsigned int, unsigned int, unsigned int, unsigned int);

void func_096CE8(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int unused)
{
    func_096D40(a & 0xFFFF, b & 0xFFFF, c & 0xFFFF, d & 0xFFFF);
}
