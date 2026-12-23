/* RAC5 role
 * Symbol: func_1A7050
 * Name: AddScaledGlow
 * Kind: descriptive
 * Subsystem: Effects / Lights
 * Confidence: high
 * Behavior: Adds one point light at a position. Its size is interpolated
 *   between two values by a fraction, and the red, green and blue channels of
 *   the given color are multiplied by the same fraction while the alpha is set
 *   to 255.
 * Evidence: func_094C30 appends a light with position, color and size to a
 *   table of 128 entries. The three channels are taken from bits 0, 8 and 16
 *   of the color.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1A7050; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1A7050 */
extern void func_094C30(const float *position, unsigned int color, float size);

static inline unsigned int ScaleColor(unsigned int color, float scale)
{
    int red = (color & 0xFF) * scale;
    int green = ((color >> 8) & 0xFF) * scale;
    int blue = ((color >> 16) & 0xFF) * scale;

    return 0xFF000000 | (blue << 16) | (green << 8) | red;
}

void func_1A7050(const float *position, unsigned int color, float from, float to, float fraction)
{
    float size = (to - from) * fraction + from;

    func_094C30(position, ScaleColor(color, fraction), size);
}
