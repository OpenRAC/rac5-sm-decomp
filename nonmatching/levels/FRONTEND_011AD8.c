/* RAC5 role
 * Symbol: func_011AD8
 * Name: DrawTextureCentered
 * Kind: descriptive
 * Subsystem: 2D drawing / Textures
 * Confidence: high
 * Behavior: Selects a texture and draws all of it as a rotated rectangle
 *   centered on a point. The size is the given width and height multiplied
 *   by two scale factors and truncated to 16 bits; the texture coordinates
 *   run from 0.5 to the texture width and height plus 0.5. Four corner
 *   colors and the angle are passed on, with the largest 24-bit depth.
 * Evidence: func_008AF8 and func_008B28 are the accepted TEXMGR_GetWidth
 *   and TEXMGR_GetHeight, and func_009340 receives the corner coordinates,
 *   the centered rectangle, the colors, the angle and 0xFFFFFF. The two
 *   branches for sizes above 480 by 272 and below make the same call.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x011AD8; 21 USA placements
 */

/* USA FRONTEND.REL:0x011AD8, 744 bytes, 21 placements; measured 23 December 2026.
 * Profile gnu-ee-trial-stack-slots, assembler r5900-loop6, options default.
 * Compiled 740 bytes; 16 differing words by position, 1 after alignment; first difference
 * +0x1BC. No matching credit.
 * Remaining difference: one alignment nop before the second restore of the saved registers.
 * The compiler writes that alignment for a loop note behind the second draw call; an empty
 * do/while(0) there makes every placement exact, but it is refused as an empty loop. Groups
 * of real statements, one-pass loops, early returns and a switch move registers instead.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* FRONTEND:0x011AD8 -- draws a whole texture centered on a point, scaled in both directions and rotated. */
extern void func_007ED8(unsigned int texture);
extern unsigned int func_008AF8(unsigned int texture);
extern unsigned int func_008B28(unsigned int texture);
extern void func_009340(float left, float top, float right, float bottom, short x, short y, short width, short height,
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

    func_009340(0.5f, 0.5f, textureWidth + 0.5f, textureHeight + 0.5f, left, top, w, h,
                color0, color1, color2, color3, angle, 0xFFFFFF);
}

void func_011AD8(unsigned int texture, short x, short y, unsigned short width, unsigned short height,
                 float scaleX, float scaleY, float angle,
                 unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3)
{
    unsigned int textureWidth;
    unsigned int textureHeight;
    float matrix[4][4]; /* unused; the retail frame reserves these 64 bytes */

    func_007ED8(texture);
    textureWidth = func_008AF8(texture);
    textureHeight = func_008B28(texture);
    width = (int)(width * scaleX);
    height = (int)(height * scaleY);
    if (width > 480 || height > 272)
        DrawCentered(texture, x, y, width, height, textureWidth, textureHeight, angle, color0, color1, color2, color3);
    else
        DrawCentered(texture, x, y, width, height, textureWidth, textureHeight, angle, color0, color1, color2, color3);
}
