/* RAC5 role
 * Symbol: func_0A9A30
 * Name: DrawMeterElement
 * Kind: descriptive
 * Subsystem: HUD / Meters
 * Confidence: medium
 * Behavior: Draws one 0x20-byte meter element when its fade word is not
 *   zero. It draws the element's frame glyph at its center, a dark border and
 *   a background box inside the glyph's bounds, then a two-color gradient bar
 *   whose width is the glyph width times the element's level. When the marker
 *   flag is set it draws a second glyph at the end of the fill. All colors
 *   take their alpha from the fade value.
 * Evidence: Neighboring functions of the module initialize the same table
 *   with sizes, two colors and a zero level, and write the level. func_0A5478
 *   returns the bounds of a glyph id, func_0A3220 draws a box and func_0A32B0
 *   a box with four corner colors. Which screen owns the elements is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0A9A30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0A9A30 */
typedef struct {
    int x;
    int y;
    int w;
    int h;
} Rect;

typedef struct {
    int w00;
    int fade;
    unsigned int startColor;
    unsigned int endColor;
    unsigned char marker;
    char pad11[3];
    float level;
    int centerX;
    int centerY;
} El;

extern El D_002F8E68[];

extern void func_0A6170(int id, int a, int x, int y, unsigned int color, float f0, float f1, float f2, float f3);
extern int func_0A5478(unsigned int id, Rect *out, float v);
extern void func_09F520(Rect *r, int x);
extern void func_09F570(Rect *r, int y);
extern int func_09F450(Rect *r);
extern int func_09F3F0(Rect *r);
extern int func_09F420(Rect *r);
extern void func_0A3220(short left, short top, short right, short bottom, unsigned int color);
extern void func_0A32B0(float scale_x, float scale_y, float scale_z, short left, short top, short right,
                        short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);

static __inline__ void DrawGlyph(int id, int x, int y, unsigned int color)
{
    func_0A6170(id, 1, x, y, color, 1.0f, 1.0f, 0.0f, 0.0f);
}

static __inline__ unsigned int Fade(unsigned char alpha, unsigned int color)
{
    return color | (alpha << 24);
}

void func_0A9A30(int index)
{
    Rect r;
    Rect m;
    int fill;
    int x;
    int y;

    if (D_002F8E68[index].fade == 0)
        return;
    DrawGlyph(0x486, D_002F8E68[index].centerX, D_002F8E68[index].centerY, Fade(D_002F8E68[index].fade, 0xFFFFFF));
    func_0A5478(0x40, &r, 0.0f);
    func_09F520(&r, D_002F8E68[index].centerX);
    func_09F570(&r, D_002F8E68[index].centerY);
    func_0A3220(r.x - 1, r.y - 1, r.w + 1, r.h + 1, Fade(D_002F8E68[index].fade, 0x202020));
    func_0A3220(r.x, r.y, r.w, r.h, Fade(D_002F8E68[index].fade, 0));
    fill = (int)((float)func_09F450(&r) * D_002F8E68[index].level);
    if (D_002F8E68[index].level > 0.0f) {
        func_0A32B0(1.0f, 1.0f, 0.0f, r.x + 1, r.y, r.x + fill, r.h + 1,
                    Fade(D_002F8E68[index].fade, D_002F8E68[index].startColor & 0xFFFFFF),
                    Fade(D_002F8E68[index].fade, D_002F8E68[index].endColor & 0xFFFFFF),
                    Fade(D_002F8E68[index].fade, D_002F8E68[index].startColor & 0xFFFFFF),
                    Fade(D_002F8E68[index].fade, D_002F8E68[index].endColor & 0xFFFFFF));
    }
    if (D_002F8E68[index].marker) {
        func_0A5478(0x3F, &m, 0.0f);
        func_09F520(&m, r.x + fill);
        func_09F570(&m, D_002F8E68[index].centerY);
        x = func_09F3F0(&m);
        y = func_09F420(&m);
        DrawGlyph(0x485, x, y, Fade(D_002F8E68[index].fade, 0xFFFFFF));
    }
}
