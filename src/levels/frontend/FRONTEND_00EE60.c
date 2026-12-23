/* RAC5 role
 * Symbol: func_00EE60
 * Name: DrawIconInRectangle
 * Kind: descriptive
 * Subsystem: Interface / Icons
 * Confidence: high
 * Behavior: Draws the icon with the given number into a rectangle in one
 *   color. It looks the texture up in D_002F9D0 and passes it with the
 *   rectangle and the color to func_00ECC0.
 * Evidence: func_00ECC0 splits the rectangle into its four edges for the
 *   drawing call. The pause menu drawing at FRONTEND:0x012A18 calls it for the
 *   icons of the menu items.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00EE60; 41 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x00EE60 */
extern int D_002F9D0[];
void func_00EE60(int index, void *rect, int color);

void func_00EE60(int index, void *rect, int color)
{
    func_00ECC0(D_002F9D0[index], rect, color);
}
