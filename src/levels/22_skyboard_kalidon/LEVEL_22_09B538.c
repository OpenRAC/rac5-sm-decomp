/* RAC5 role
 * Symbol: func_09B538
 * Name: DrawTextureWindow
 * Kind: descriptive
 * Subsystem: Rendering / Sprites
 * Confidence: high
 * Behavior: Selects a texture and draws one rectangle of it: the four 16-bit
 *   texture coordinates are converted to float and moved by half a texel, and
 *   the corner coordinates become a position with a width and a height. The
 *   color is always 0xFFFFFF and the depth argument is passed through.
 *   Rectangles larger than 480 by 272 take a separate branch that makes the
 *   same call.
 * Evidence: func_091530 selects the texture by its number and func_092690
 *   draws the textured rectangle. Why the size test exists while both branches
 *   make the same call is unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x09B538; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x09B538 */
extern void func_091530(unsigned int texture);
extern void func_092690(short x, short y, short width, short height, float s0, float t0, float s1, float t1, unsigned int depth, unsigned int color);

void func_09B538(unsigned int texture, short left, short top, short right, short bottom, unsigned short s0, unsigned short t0, unsigned short s1, unsigned short t1, unsigned int depth)
{
    func_091530(texture);
    if (right - left > 480 || bottom - top > 272) {
        func_092690(left, top, right - left, bottom - top, (float)s0 + 0.5f, (float)t0 + 0.5f, (float)s1 + 0.5f, (float)t1 + 0.5f, depth, 0xFFFFFF);
    } else {
        func_092690(left, top, right - left, bottom - top, (float)s0 + 0.5f, (float)t0 + 0.5f, (float)s1 + 0.5f, (float)t1 + 0.5f, depth, 0xFFFFFF);
    }
}
