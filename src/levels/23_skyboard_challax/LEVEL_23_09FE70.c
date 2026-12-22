/* RAC5 role
 * Symbol: func_09FE70
 * Name: SetClipRectangle
 * Kind: descriptive
 * Subsystem: Graphics / Clipping
 * Confidence: high
 * Behavior: Sets the clip rectangle for the following drawing. Reduces the
 *   four edges to 16 bits and passes them to func_09FEC8. The fifth argument
 *   is not read.
 * Evidence: func_09FEC8 transforms the rectangle by the active projection
 *   and writes the scissor register of the graphics chip. The callers pass a
 *   fifth value, 1 on one menu page, whose meaning is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x09FE70; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x09FE70 */
void func_09FEC8(unsigned int, unsigned int, unsigned int, unsigned int);

void func_09FE70(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int unused)
{
    func_09FEC8(a & 0xFFFF, b & 0xFFFF, c & 0xFFFF, d & 0xFFFF);
}
