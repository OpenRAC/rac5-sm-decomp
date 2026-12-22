/* RAC5 role
 * Symbol: func_0A05C8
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
 *   with sizes, two colors and a zero level, and write the level. func_09BE08
 *   returns the bounds of a glyph id, func_099BB0 draws a box and func_099C40
 *   a box with four corner colors. Which screen owns the elements is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A05C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A05C8 */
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

extern El D_002760A8[];

extern void func_09CB00(int id, int a, int x, int y, unsigned int color, float f0, float f1, float f2, float f3);
extern int func_09BE08(unsigned int id, Rect *out, float v);
extern void func_095E50(Rect *r, int x);
extern void func_095EA0(Rect *r, int y);
extern int func_095D80(Rect *r);
extern int func_095D20(Rect *r);
extern int func_095D50(Rect *r);
extern void func_099BB0(short left, short top, short right, short bottom, unsigned int color);
extern void func_099C40(float scale_x, float scale_y, float scale_z, short left, short top, short right,
                        short bottom, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);

static __inline__ void DrawGlyph(int id, int x, int y, unsigned int color)
{
    func_09CB00(id, 1, x, y, color, 1.0f, 1.0f, 0.0f, 0.0f);
}

static __inline__ unsigned int Fade(unsigned char alpha, unsigned int color)
{
    return color | (alpha << 24);
}

void func_0A05C8(int index)
{
    Rect r;
    Rect m;
    int fill;
    int x;
    int y;

    if (D_002760A8[index].fade == 0)
        return;
    DrawGlyph(0x486, D_002760A8[index].centerX, D_002760A8[index].centerY, Fade(D_002760A8[index].fade, 0xFFFFFF));
    func_09BE08(0x40, &r, 0.0f);
    func_095E50(&r, D_002760A8[index].centerX);
    func_095EA0(&r, D_002760A8[index].centerY);
    func_099BB0(r.x - 1, r.y - 1, r.w + 1, r.h + 1, Fade(D_002760A8[index].fade, 0x202020));
    func_099BB0(r.x, r.y, r.w, r.h, Fade(D_002760A8[index].fade, 0));
    fill = (int)((float)func_095D80(&r) * D_002760A8[index].level);
    if (D_002760A8[index].level > 0.0f) {
        func_099C40(1.0f, 1.0f, 0.0f, r.x + 1, r.y, r.x + fill, r.h + 1,
                    Fade(D_002760A8[index].fade, D_002760A8[index].startColor & 0xFFFFFF),
                    Fade(D_002760A8[index].fade, D_002760A8[index].endColor & 0xFFFFFF),
                    Fade(D_002760A8[index].fade, D_002760A8[index].startColor & 0xFFFFFF),
                    Fade(D_002760A8[index].fade, D_002760A8[index].endColor & 0xFFFFFF));
    }
    if (D_002760A8[index].marker) {
        func_09BE08(0x3F, &m, 0.0f);
        func_095E50(&m, r.x + fill);
        func_095EA0(&m, D_002760A8[index].centerY);
        x = func_095D20(&m);
        y = func_095D50(&m);
        DrawGlyph(0x485, x, y, Fade(D_002760A8[index].fade, 0xFFFFFF));
    }
}
