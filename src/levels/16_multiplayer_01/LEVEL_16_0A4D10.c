/* RAC5 role
 * Symbol: func_0A4D10
 * Name: DrawScopeOverlayForPlayer
 * Kind: inferred
 * Subsystem: Hud / Scope
 * Confidence: medium
 * Behavior: Draws the scope overlay of one of two players in a split screen;
 *   the overlay is moved 8 pixels up for player 0 and 8 down for the other. It
 *   draws a frame from one texture in four mirrored quarters with clamped
 *   coordinates, then a column of 20-pixel marks from a second texture whose
 *   count grows with a value between 0 and 1, and last four thin bars that
 *   form a cross. The opacity and the bar color come from tables indexed by
 *   the player. A texture handle of 0xFFFFFFFF skips its part.
 * Evidence: func_092E60 and func_092E90 return the texture sizes,
 *   func_09B618 draws a rectangle with texture coordinates, func_09B838 draws
 *   one without, and func_09ABA0 fills a rectangle;
 *   dlib_displist_set_tex_clamp switches the clamp mode around the frame. The
 *   only caller tests the same opacity table. That the marks show a zoom level
 *   is inferred from the layout.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A4D10; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A4D10 */
extern unsigned int D_001AA744;
extern unsigned int D_001AA748;
extern int D_001AA758[];
extern float D_001AA760[];
extern int D_001AA768[];
extern char db_dlist[];

extern void func_097540(unsigned int mode, float *offset);
extern int func_092E60(unsigned int texture);
extern int func_092E90(unsigned int texture);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(void *list, int u, int v);
extern void func_09B618(unsigned int texture, short left, short top, short right, short bottom, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern void func_09B838(unsigned int texture, short left, short top, short right, short bottom, unsigned int color);
extern void func_09ABA0(short left, short top, short right, short bottom, unsigned int color);

static __inline__ unsigned short LastTexel(int size)
{
    return size - 1;
}

void func_0A4D10(int player)
{
    int offset = 8;
    unsigned int color;

    func_097540(player, 0);
    if (player == 0) {
        offset = -8;
    }
    if (D_001AA744 != 0xFFFFFFFF) {
        void *list = *(void **)(db_dlist + 0x54);
        int width;
        int height;
        unsigned int white;

        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
        width = func_092E60(D_001AA744);
        height = func_092E90(D_001AA744);
        white = (D_001AA758[player] << 24) | 0xFFFFFF;
        func_09B618(D_001AA744, -0x20, offset - 8, 0x40, offset + 0x90, 1, 0, LastTexel(width), LastTexel(height), white);
        func_09B618(D_001AA744, -0x20, offset + 0x90, 0x40, offset + 0x118, 1, LastTexel(height), LastTexel(width), 0, white);
        func_09B618(D_001AA744, 0x1A0, offset - 8, 0x200, offset + 0x90, LastTexel(width), 0, 1, LastTexel(height), white);
        func_09B618(D_001AA744, 0x1A0, offset + 0x90, 0x200, offset + 0x118, LastTexel(width), LastTexel(height), 1, 0, white);
        dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    }
    if (D_001AA748 != 0xFFFFFFFF) {
        unsigned int white = (D_001AA758[player] << 24) | 0xFFFFFF;
        int count = (int)(D_001AA760[player] * 7.0f + 1.0f);
        short top = 200;
        int i;

        for (i = 0; i < count; i++) {
            func_09B838(D_001AA748, 0x1B8, top, 0x1D8, top + 16, white);
            top -= 20;
        }
    }
    color = (D_001AA768[player] & 0xFFFFFF) | (D_001AA758[player] << 24);
    func_09ABA0(0xEF, offset + 0x28, 0xF1, offset + 0x68, color);
    func_09ABA0(0xEF, offset + 0xA8, 0xF1, offset + 0xE8, color);
    func_09ABA0(0x90, offset + 0x87, 0xD0, offset + 0x89, color);
    func_09ABA0(0x110, offset + 0x87, 0x150, offset + 0x89, color);
}
