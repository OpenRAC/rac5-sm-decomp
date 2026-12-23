/* RAC5 role
 * Symbol: func_0B0F90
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
 * Evidence: func_1324B0 returns a localized text for an identifier from
 *   D_002115E0, func_0AC4B0 and func_0AC540 fill rectangles, and func_0B1620
 *   receives the x and z of the three positions in D_00327920 and of
 *   D_001FC170, which fits markers on a map. D_001FC15C is divided by
 *   D_001FC168 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B0F90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B0F90 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001FC158;
extern float D_001FC15C;
extern float D_001FC160;
extern int D_001FC164;
extern float D_001FC168;
extern Vec3 D_001FC170;
extern int D_001FC17C;
extern unsigned int D_001FC180;
extern char D_002115B8[];
extern char D_002115C0[];
extern char D_002115C8[];
extern int D_002115E0[];
extern unsigned int D_002115F0[];
extern unsigned int D_00211600[];
extern char D_00327810[];
extern Vec3 D_00327920[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AC4B0(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AC540(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A8CA0(int color);
extern void func_0AA460(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A9B58(short x, short y, const char *text, float width, float height);
extern int func_1324B0(int id);
extern int func_02A3F0(unsigned int bit);
extern int func_0A3CF0(unsigned int texture);
extern int func_0A3D20(unsigned int texture);
extern void func_0ACF28(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0AD148(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B1620(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0B1620(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0B1620(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0B0F90(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001FC17C == 0)
        return;
    func_0AC4B0(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001FC17C));
    func_0AC4B0(460, 10, 476, 110, WithAlpha(0, D_001FC17C));
    fill = (int)(D_001FC15C * 100.0f / D_001FC168);
    if (D_001FC158)
        func_0AC4B0(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001FC17C));
    else
        func_0AC540(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A8CA0(WithAlpha(0xFFFFFF, D_001FC17C));
    whole = (int)D_001FC160;
    sprintf(D_00327810, D_002115B8, (int)((D_001FC160 - whole) * 100.0f));
    func_0AA460(461, 126, D_00327810, 7.799999713897705f, 0.65f, 0.65f);
    func_0A9B58(457, 126, D_002115C0, 0.65f, 0.65f);
    sprintf(D_00327810, D_002115C8, whole);
    length = strlen(D_00327810);
    func_0AA460(457 - (int)(length * 1.5f * 12.0f), 130, D_00327810, 18.0f, 1.5f, 1.5f);
    name = func_1324B0(D_002115E0[D_001FC164]);
    if (name) {
        func_0A8CA0(WithAlpha(D_002115F0[D_001FC164], D_001FC17C));
        func_0A9B58(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0AC4B0(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001FC17C));
    func_0AC4B0(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001FC17C));
    func_0AC4B0(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001FC17C));
    func_0AC4B0(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001FC17C));
    alpha = (int)(D_001FC17C * 0.5f);
    if (D_001FC180 != 0xFFFFFFFF) {
        if (func_02A3F0(4)) {
            int width = func_0A3CF0(D_001FC180);
            int height = func_0A3D20(D_001FC180);

            func_0ACF28(D_001FC180, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0AD148(D_001FC180, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00327920, D_00211600, i, alpha);
    DrawMarker(&D_001FC170, 0xFFFFFF, alpha);
}
