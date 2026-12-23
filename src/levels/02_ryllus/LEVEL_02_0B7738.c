/* RAC5 role
 * Symbol: func_0B7738
 * Name: HUD_DrawTriangle
 * Kind: descriptive
 * Subsystem: Interface / Primitive drawing
 * Confidence: high
 * Behavior: Draws a triangle in one color. It shortens the six corner
 *   coordinates to 16 bits and passes each corner with the color to
 *   func_0B7728. The three depth values are not read.
 * Evidence: The pause menu drawing at FRONTEND:0x012A18 calls it for the two
 *   scroll arrows with three corners, a color and the depth 0 for each corner.
 *   The same function in OpenRAC/rac-sac-decomp is named HUD_DrawTriangle,
 *   with six short, one unsigned and three float parameters.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0B7738; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0B7738 */
void func_0B7728();

void func_0B7738(int a0, int a1, int a2, int a3, int t0, int t1, int t2, float depth0, float depth1, float depth2)
{
    func_0B7728((short)a0, (short)a1, t2, (short)a2, (short)a3, t2, (short)t0, (short)t1, t2);
}
