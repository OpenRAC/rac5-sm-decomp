/* RAC5 role
 * Symbol: func_0B3BA0
 * Name: DrawIconCentered
 * Kind: descriptive
 * Subsystem: 2D drawing / Icons
 * Confidence: high
 * Behavior: Draws an icon of the table by its index: it looks up the texture
 *   and passes the position, the size, the two scale factors, the angle and
 *   the four corner colors on.
 * Evidence: func_0B7440 draws a texture centered on a point and takes the
 *   scale factors and the angle in float registers. This function has the same
 *   arguments in the same registers and changes only the first one, with a
 *   value from D_00210990.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0B3BA0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0B3BA0 */
extern void *D_00210990[];
extern void func_0B7440(void *icon, short x, short y, unsigned short width, unsigned short height,
                        float scaleX, float scaleY, float angle, int color0, int color1, int color2, int color3);

void func_0B3BA0(int index, short first, short second, unsigned short third,
                 float scaleX, float scaleY, unsigned short fourth, int fifth, int sixth,
                 int seventh, int eighth, float angle)
{
    void **icons = D_00210990;
    void *icon = icons[index];
    func_0B7440(icon, first, second, third, fourth, scaleX, scaleY, angle,
                fifth, sixth, seventh, eighth);
}
