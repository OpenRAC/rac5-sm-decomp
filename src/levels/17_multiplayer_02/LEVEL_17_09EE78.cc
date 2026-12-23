/* RAC5 role
 * Symbol: func_09EE78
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
 * Evidence: func_10E8A8 returns a localized text for an identifier from
 *   D_001B9790, func_09A098 and func_09A128 fill rectangles, and func_09F480
 *   receives the x and z of the three positions in D_00266F30 and of
 *   D_0019D7B0, which fits markers on a map. D_0019D79C is divided by
 *   D_0019D7A8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x09EE78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x09EE78 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_0019D798;
extern float D_0019D79C;
extern float D_0019D7A0;
extern int D_0019D7A4;
extern float D_0019D7A8;
extern Vec3 D_0019D7B0;
extern int D_0019D7BC;
extern unsigned int D_0019D7C0;
extern char D_001B9768[];
extern char D_001B9770[];
extern char D_001B9778[];
extern int D_001B9790[];
extern unsigned int D_001B97A0[];
extern unsigned int D_001B97B0[];
extern char D_00266E20[];
extern Vec3 D_00266F30[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_09A098(short x, short y, short right, short bottom, unsigned int color);
extern void func_09A128(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_096858(int color);
extern void func_098048(short x, short y, const char *text, float advance, float width, float height);
extern void func_097740(short x, short y, const char *text, float width, float height);
extern int func_10E8A8(int id);
extern int func_0277B8(unsigned int bit);
extern int func_092358(unsigned int texture);
extern int func_092388(unsigned int texture);
extern void func_09AB10(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_09AD30(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_09F480(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_09F480(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_09F480(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_09EE78(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0019D7BC == 0)
        return;
    func_09A098(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0019D7BC));
    func_09A098(460, 10, 476, 110, WithAlpha(0, D_0019D7BC));
    fill = (int)(D_0019D79C * 100.0f / D_0019D7A8);
    if (D_0019D798)
        func_09A098(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0019D7BC));
    else
        func_09A128(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_096858(WithAlpha(0xFFFFFF, D_0019D7BC));
    whole = (int)D_0019D7A0;
    sprintf(D_00266E20, D_001B9768, (int)((D_0019D7A0 - whole) * 100.0f));
    func_098048(461, 126, D_00266E20, 7.799999713897705f, 0.65f, 0.65f);
    func_097740(457, 126, D_001B9770, 0.65f, 0.65f);
    sprintf(D_00266E20, D_001B9778, whole);
    length = strlen(D_00266E20);
    func_098048(457 - (int)(length * 1.5f * 12.0f), 130, D_00266E20, 18.0f, 1.5f, 1.5f);
    name = func_10E8A8(D_001B9790[D_0019D7A4]);
    if (name) {
        func_096858(WithAlpha(D_001B97A0[D_0019D7A4], D_0019D7BC));
        func_097740(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_09A098(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0019D7BC));
    func_09A098(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0019D7BC));
    func_09A098(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0019D7BC));
    func_09A098(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0019D7BC));
    alpha = (int)(D_0019D7BC * 0.5f);
    if (D_0019D7C0 != 0xFFFFFFFF) {
        if (func_0277B8(4)) {
            int width = func_092358(D_0019D7C0);
            int height = func_092388(D_0019D7C0);

            func_09AB10(D_0019D7C0, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_09AD30(D_0019D7C0, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00266F30, D_001B97B0, i, alpha);
    DrawMarker(&D_0019D7B0, 0xFFFFFF, alpha);
}
