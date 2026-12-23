/* RAC5 role
 * Symbol: func_0B0D10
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
 * Evidence: func_130878 returns a localized text for an identifier from
 *   D_0022A4E0, func_0AC230 and func_0AC2C0 fill rectangles, and func_0B1408
 *   receives the x and z of the three positions in D_003427A0 and of
 *   D_002147F0, which fits markers on a map. D_002147DC is divided by
 *   D_002147E8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B0D10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B0D10 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_002147D8;
extern float D_002147DC;
extern float D_002147E0;
extern int D_002147E4;
extern float D_002147E8;
extern Vec3 D_002147F0;
extern int D_002147FC;
extern unsigned int D_00214800;
extern char D_0022A4B8[];
extern char D_0022A4C0[];
extern char D_0022A4C8[];
extern int D_0022A4E0[];
extern unsigned int D_0022A4F0[];
extern unsigned int D_0022A500[];
extern char D_00342690[];
extern Vec3 D_003427A0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AC230(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AC2C0(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A8A20(int color);
extern void func_0AA1E0(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A98D8(short x, short y, const char *text, float width, float height);
extern int func_130878(int id);
extern int func_02A1E8(unsigned int bit);
extern int func_0A3A70(unsigned int texture);
extern int func_0A3AA0(unsigned int texture);
extern void func_0ACCA8(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0ACEC8(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B1408(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0B1408(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0B1408(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0B0D10(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_002147FC == 0)
        return;
    func_0AC230(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_002147FC));
    func_0AC230(460, 10, 476, 110, WithAlpha(0, D_002147FC));
    fill = (int)(D_002147DC * 100.0f / D_002147E8);
    if (D_002147D8)
        func_0AC230(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_002147FC));
    else
        func_0AC2C0(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A8A20(WithAlpha(0xFFFFFF, D_002147FC));
    whole = (int)D_002147E0;
    sprintf(D_00342690, D_0022A4B8, (int)((D_002147E0 - whole) * 100.0f));
    func_0AA1E0(461, 126, D_00342690, 7.799999713897705f, 0.65f, 0.65f);
    func_0A98D8(457, 126, D_0022A4C0, 0.65f, 0.65f);
    sprintf(D_00342690, D_0022A4C8, whole);
    length = strlen(D_00342690);
    func_0AA1E0(457 - (int)(length * 1.5f * 12.0f), 130, D_00342690, 18.0f, 1.5f, 1.5f);
    name = func_130878(D_0022A4E0[D_002147E4]);
    if (name) {
        func_0A8A20(WithAlpha(D_0022A4F0[D_002147E4], D_002147FC));
        func_0A98D8(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0AC230(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_002147FC));
    func_0AC230(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_002147FC));
    func_0AC230(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_002147FC));
    func_0AC230(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_002147FC));
    alpha = (int)(D_002147FC * 0.5f);
    if (D_00214800 != 0xFFFFFFFF) {
        if (func_02A1E8(4)) {
            int width = func_0A3A70(D_00214800);
            int height = func_0A3AA0(D_00214800);

            func_0ACCA8(D_00214800, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0ACEC8(D_00214800, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_003427A0, D_0022A500, i, alpha);
    DrawMarker(&D_002147F0, 0xFFFFFF, alpha);
}
