/* RAC5 role
 * Symbol: func_0B61E0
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
 * Evidence: func_13E930 returns a localized text for an identifier from
 *   D_0022AF60, func_0B1700 and func_0B1790 fill rectangles, and func_0B6870
 *   receives the x and z of the three positions in D_00342120 and of
 *   D_00215630, which fits markers on a map. D_0021561C is divided by
 *   D_00215628 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B61E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B61E0 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_00215618;
extern float D_0021561C;
extern float D_00215620;
extern int D_00215624;
extern float D_00215628;
extern Vec3 D_00215630;
extern int D_0021563C;
extern unsigned int D_00215640;
extern char D_0022AF38[];
extern char D_0022AF40[];
extern char D_0022AF48[];
extern int D_0022AF60[];
extern unsigned int D_0022AF70[];
extern unsigned int D_0022AF80[];
extern char D_00342010[];
extern Vec3 D_00342120[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0B1700(short x, short y, short right, short bottom, unsigned int color);
extern void func_0B1790(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0ADEF0(int color);
extern void func_0AF6B0(short x, short y, const char *text, float advance, float width, float height);
extern void func_0AEDA8(short x, short y, const char *text, float width, float height);
extern int func_13E930(int id);
extern int func_029E98(unsigned int bit);
extern int func_0A8F00(unsigned int texture);
extern int func_0A8F30(unsigned int texture);
extern void func_0B2178(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0B2398(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B6870(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0B6870(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0B6870(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0B61E0(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0021563C == 0)
        return;
    func_0B1700(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0021563C));
    func_0B1700(460, 10, 476, 110, WithAlpha(0, D_0021563C));
    fill = (int)(D_0021561C * 100.0f / D_00215628);
    if (D_00215618)
        func_0B1700(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0021563C));
    else
        func_0B1790(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0ADEF0(WithAlpha(0xFFFFFF, D_0021563C));
    whole = (int)D_00215620;
    sprintf(D_00342010, D_0022AF38, (int)((D_00215620 - whole) * 100.0f));
    func_0AF6B0(461, 126, D_00342010, 7.799999713897705f, 0.65f, 0.65f);
    func_0AEDA8(457, 126, D_0022AF40, 0.65f, 0.65f);
    sprintf(D_00342010, D_0022AF48, whole);
    length = strlen(D_00342010);
    func_0AF6B0(457 - (int)(length * 1.5f * 12.0f), 130, D_00342010, 18.0f, 1.5f, 1.5f);
    name = func_13E930(D_0022AF60[D_00215624]);
    if (name) {
        func_0ADEF0(WithAlpha(D_0022AF70[D_00215624], D_0021563C));
        func_0AEDA8(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0B1700(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0021563C));
    func_0B1700(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0021563C));
    func_0B1700(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0021563C));
    func_0B1700(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0021563C));
    alpha = (int)(D_0021563C * 0.5f);
    if (D_00215640 != 0xFFFFFFFF) {
        if (func_029E98(4)) {
            int width = func_0A8F00(D_00215640);
            int height = func_0A8F30(D_00215640);

            func_0B2178(D_00215640, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0B2398(D_00215640, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00342120, D_0022AF80, i, alpha);
    DrawMarker(&D_00215630, 0xFFFFFF, alpha);
}
