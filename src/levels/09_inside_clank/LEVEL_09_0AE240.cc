/* RAC5 role
 * Symbol: func_0AE240
 * Name: DrawTravelOverlay
 * Kind: inferred
 * Subsystem: HUD / Overlay
 * Confidence: medium
 * Behavior: Draws an overlay while its alpha is not zero: a framed vertical
 *   gauge filled in proportion to a value, a number with two decimals, a
 *   localized label in one of the colors of a table, a framed picture, and
 *   four markers. The gauge is drawn with one plain color or with a two-color
 *   gradient, depending on a flag. The picture and the markers use half of the
 *   alpha.
 * Evidence: func_12B448 returns a localized text for an identifier from
 *   D_001FB1E0, func_0A9760 and func_0A97F0 fill rectangles, and func_0AE8D0
 *   receives the x and z of the three positions in D_0030F0A0 and of
 *   D_001E5F70, which fits markers on a map. D_001E5F5C is divided by
 *   D_001E5F68 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0AE240; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0AE240 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001E5F58;
extern float D_001E5F5C;
extern float D_001E5F60;
extern int D_001E5F64;
extern float D_001E5F68;
extern Vec3 D_001E5F70;
extern int D_001E5F7C;
extern unsigned int D_001E5F80;
extern char D_001FB1B8[];
extern char D_001FB1C0[];
extern char D_001FB1C8[];
extern int D_001FB1E0[];
extern unsigned int D_001FB1F0[];
extern unsigned int D_001FB200[];
extern char D_0030EF90[];
extern Vec3 D_0030F0A0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A9760(short x, short y, short right, short bottom, unsigned int color);
extern void func_0A97F0(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A5F50(int color);
extern void func_0A7710(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A6E08(short x, short y, const char *text, float width, float height);
extern int func_12B448(int id);
extern int func_029258(unsigned int bit);
extern int func_0A0FA0(unsigned int texture);
extern int func_0A0FD0(unsigned int texture);
extern void func_0AA1D8(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0AA3F8(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0AE8D0(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0AE8D0(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0AE8D0(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0AE240(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001E5F7C == 0)
        return;
    func_0A9760(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001E5F7C));
    func_0A9760(460, 10, 476, 110, WithAlpha(0, D_001E5F7C));
    fill = (int)(D_001E5F5C * 100.0f / D_001E5F68);
    if (D_001E5F58)
        func_0A9760(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001E5F7C));
    else
        func_0A97F0(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A5F50(WithAlpha(0xFFFFFF, D_001E5F7C));
    whole = (int)D_001E5F60;
    sprintf(D_0030EF90, D_001FB1B8, (int)((D_001E5F60 - whole) * 100.0f));
    func_0A7710(461, 126, D_0030EF90, 7.799999713897705f, 0.65f, 0.65f);
    func_0A6E08(457, 126, D_001FB1C0, 0.65f, 0.65f);
    sprintf(D_0030EF90, D_001FB1C8, whole);
    length = strlen(D_0030EF90);
    func_0A7710(457 - (int)(length * 1.5f * 12.0f), 130, D_0030EF90, 18.0f, 1.5f, 1.5f);
    name = func_12B448(D_001FB1E0[D_001E5F64]);
    if (name) {
        func_0A5F50(WithAlpha(D_001FB1F0[D_001E5F64], D_001E5F7C));
        func_0A6E08(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0A9760(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001E5F7C));
    func_0A9760(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001E5F7C));
    func_0A9760(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001E5F7C));
    func_0A9760(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001E5F7C));
    alpha = (int)(D_001E5F7C * 0.5f);
    if (D_001E5F80 != 0xFFFFFFFF) {
        if (func_029258(4)) {
            int width = func_0A0FA0(D_001E5F80);
            int height = func_0A0FD0(D_001E5F80);

            func_0AA1D8(D_001E5F80, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0AA3F8(D_001E5F80, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_0030F0A0, D_001FB200, i, alpha);
    DrawMarker(&D_001E5F70, 0xFFFFFF, alpha);
}
