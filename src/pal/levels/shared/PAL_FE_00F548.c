/* RAC5 role
 * Symbol: func_PAL_FE_00F548
 * Name: DrawOffsetTextureWindow
 * Kind: descriptive
 * Subsystem: Renderer / Sprites
 * Confidence: high
 * Behavior: Selects a texture and draws the requested window with half-texel sampling and a fixed depth.
 * Evidence: Both size paths call the offset renderer. Its first trailing argument supplies the tint.
 * Scope: SCES_550.19, FRONTEND.REL + 0x00F548
 */

extern void func_007ED8(unsigned int texture);
extern void func_PAL_FE_009378(short x, short y, short width, short height, float s0, float t0, float s1, float t1, unsigned int color, unsigned int depth);

void func_PAL_FE_00F548(unsigned int texture, short left, short top, short right, short bottom, unsigned short s0, unsigned short t0, unsigned short s1, unsigned short t1, unsigned int tint)
{
    func_007ED8(texture);
    if (right - left > 480 || bottom - top > 272) {
        func_PAL_FE_009378(left, top, right - left, bottom - top, (float)s0 + 0.5f, (float)t0 + 0.5f, (float)s1 + 0.5f, (float)t1 + 0.5f, tint, 0xFFFFFF);
    } else {
        func_PAL_FE_009378(left, top, right - left, bottom - top, (float)s0 + 0.5f, (float)t0 + 0.5f, (float)s1 + 0.5f, (float)t1 + 0.5f, tint, 0xFFFFFF);
    }
}
