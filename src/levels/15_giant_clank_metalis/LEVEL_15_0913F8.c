/* RAC5 role
 * Symbol: func_0913F8
 * Name: DrawTextureCentered
 * Kind: descriptive
 * Subsystem: 2D drawing / Textures
 * Confidence: high
 * Behavior: Selects a texture and draws all of it as a rotated rectangle
 *   centered on a point. The size is the given width and height multiplied by
 *   two scale factors and truncated to 16 bits; the texture coordinates run
 *   from 0.5 to the texture width and height plus 0.5. Four corner colors and
 *   the angle are passed on, with the largest 24-bit depth.
 * Evidence: func_0845E8 and func_084618 are the copies of the boot functions
 *   TEXMGR_GetWidth and TEXMGR_GetHeight, and func_084EA8 receives the corner
 *   coordinates, the centered rectangle, the colors, the angle and 0xFFFFFF.
 *   The two branches for sizes above 480 by 272 and below make the same call.
 *   The frame holds 64 unused bytes, and what else the second branch did is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0913F8, LEVEL_21.REL + 0x0913F8; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0913F8 */
extern void func_083818(unsigned int texture);
extern unsigned int func_0845E8(unsigned int texture);
extern unsigned int func_084618(unsigned int texture);
extern void func_084EA8(float left, float top, float right, float bottom, short x, short y, short width, short height,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3,
                        float angle, unsigned int depth);

static inline void DrawCentered(unsigned int texture, short x, short y, unsigned short width, unsigned short height,
                                unsigned int textureWidth, unsigned int textureHeight, float angle,
                                unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3)
{
    short left = x - (width >> 1);
    short top = y - (height >> 1);
    short w = width;
    short h = height;

    func_084EA8(0.5f, 0.5f, textureWidth + 0.5f, textureHeight + 0.5f, left, top, w, h,
                color0, color1, color2, color3, angle, 0xFFFFFF);
}

void func_0913F8(unsigned int texture, short x, short y, unsigned short width, unsigned short height,
                 float scaleX, float scaleY, float angle,
                 unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3)
{
    unsigned int textureWidth;
    unsigned int textureHeight;
    float unused[16]; /* unused; the retail frame reserves these 64 bytes */

    func_083818(texture);
    textureWidth = func_0845E8(texture);
    textureHeight = func_084618(texture);
    width = (int)(width * scaleX);
    height = (int)(height * scaleY);
    if (width > 480 || height > 272) {
        DrawCentered(texture, x, y, width, height, textureWidth, textureHeight, angle, color0, color1, color2, color3);
    } else {
        DrawCentered(texture, x, y, width, height, textureWidth, textureHeight, angle, color0, color1, color2, color3);
        /* FAKEMATCH: an empty group, as a debugging macro leaves it when it is switched off. Retail aligns the code
         * behind this branch, and not behind the other one, as it does for a loop; no instruction of the loop is
         * left, so what stood here is a guess. */
        do {
        } while (0);
    }
}
