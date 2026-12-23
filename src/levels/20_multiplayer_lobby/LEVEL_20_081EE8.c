/* RAC5 role
 * Symbol: func_081EE8
 * Name: HUD_SetScissoring
 * Kind: descriptive
 * Subsystem: Graphics / Clipping
 * Confidence: high
 * Behavior: Sets the clip rectangle for the following drawing. Reduces the
 *   four edges to 16 bits and passes them to func_081F40. The fifth argument
 *   is not read.
 * Evidence: func_081F40 transforms the rectangle by the active projection
 *   and writes the scissor register of the graphics chip. The same function in
 *   OpenRAC/rac-sac-decomp is named HUD_SetScissoring, with four unsigned
 *   short parameters and one bool.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x081EE8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x081EE8 */
void func_081F40(unsigned int, unsigned int, unsigned int, unsigned int);

void func_081EE8(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int unused)
{
    func_081F40(a & 0xFFFF, b & 0xFFFF, c & 0xFFFF, d & 0xFFFF);
}
