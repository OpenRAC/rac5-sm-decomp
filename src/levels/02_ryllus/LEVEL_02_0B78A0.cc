/* RAC5 role
 * Symbol: func_0B78A0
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
 * Evidence: func_138860 returns a localized text for an identifier from
 *   D_00226560, func_0B2DC0 and func_0B2E50 fill rectangles, and func_0B7F30
 *   receives the x and z of the three positions in D_0033EE20 and of
 *   D_00211130, which fits markers on a map. D_0021111C is divided by
 *   D_00211128 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0B78A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0B78A0 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_00211118;
extern float D_0021111C;
extern float D_00211120;
extern int D_00211124;
extern float D_00211128;
extern Vec3 D_00211130;
extern int D_0021113C;
extern unsigned int D_00211140;
extern char D_00226538[];
extern char D_00226540[];
extern char D_00226548[];
extern int D_00226560[];
extern unsigned int D_00226570[];
extern unsigned int D_00226580[];
extern char D_0033ED10[];
extern Vec3 D_0033EE20[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0B2DC0(short x, short y, short right, short bottom, unsigned int color);
extern void func_0B2E50(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0AF5B0(int color);
extern void func_0B0D70(short x, short y, const char *text, float advance, float width, float height);
extern void func_0B0468(short x, short y, const char *text, float width, float height);
extern int func_138860(int id);
extern int func_02ABB8(unsigned int bit);
extern int func_0AA600(unsigned int texture);
extern int func_0AA630(unsigned int texture);
extern void func_0B3838(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0B3A58(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B7F30(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0B7F30(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0B7F30(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0B78A0(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0021113C == 0)
        return;
    func_0B2DC0(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0021113C));
    func_0B2DC0(460, 10, 476, 110, WithAlpha(0, D_0021113C));
    fill = (int)(D_0021111C * 100.0f / D_00211128);
    if (D_00211118)
        func_0B2DC0(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0021113C));
    else
        func_0B2E50(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0AF5B0(WithAlpha(0xFFFFFF, D_0021113C));
    whole = (int)D_00211120;
    sprintf(D_0033ED10, D_00226538, (int)((D_00211120 - whole) * 100.0f));
    func_0B0D70(461, 126, D_0033ED10, 7.799999713897705f, 0.65f, 0.65f);
    func_0B0468(457, 126, D_00226540, 0.65f, 0.65f);
    sprintf(D_0033ED10, D_00226548, whole);
    length = strlen(D_0033ED10);
    func_0B0D70(457 - (int)(length * 1.5f * 12.0f), 130, D_0033ED10, 18.0f, 1.5f, 1.5f);
    name = func_138860(D_00226560[D_00211124]);
    if (name) {
        func_0AF5B0(WithAlpha(D_00226570[D_00211124], D_0021113C));
        func_0B0468(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0B2DC0(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0021113C));
    func_0B2DC0(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0021113C));
    func_0B2DC0(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0021113C));
    func_0B2DC0(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0021113C));
    alpha = (int)(D_0021113C * 0.5f);
    if (D_00211140 != 0xFFFFFFFF) {
        if (func_02ABB8(4)) {
            int width = func_0AA600(D_00211140);
            int height = func_0AA630(D_00211140);

            func_0B3838(D_00211140, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0B3A58(D_00211140, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_0033EE20, D_00226580, i, alpha);
    DrawMarker(&D_00211130, 0xFFFFFF, alpha);
}
