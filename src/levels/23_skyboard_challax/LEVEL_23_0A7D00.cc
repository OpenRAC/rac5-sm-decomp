/* RAC5 role
 * Symbol: func_0A7D00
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
 * Evidence: func_123C28 returns a localized text for an identifier from
 *   D_001E4760, func_0A3220 and func_0A32B0 fill rectangles, and func_0A8400
 *   receives the x and z of the three positions in D_002F8D60 and of
 *   D_001CF570, which fits markers on a map. D_001CF55C is divided by
 *   D_001CF568 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0A7D00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0A7D00 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001CF558;
extern float D_001CF55C;
extern float D_001CF560;
extern int D_001CF564;
extern float D_001CF568;
extern Vec3 D_001CF570;
extern int D_001CF57C;
extern unsigned int D_001CF580;
extern char D_001E4738[];
extern char D_001E4740[];
extern char D_001E4748[];
extern int D_001E4760[];
extern unsigned int D_001E4770[];
extern unsigned int D_001E4780[];
extern char D_002F8C50[];
extern Vec3 D_002F8D60[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A3220(short x, short y, short right, short bottom, unsigned int color);
extern void func_0A32B0(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_09FA10(int color);
extern void func_0A11D0(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A08C8(short x, short y, const char *text, float width, float height);
extern int func_123C28(int id);
extern int func_027F60(unsigned int bit);
extern int func_09AA30(unsigned int texture);
extern int func_09AA60(unsigned int texture);
extern void func_0A3C98(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0A3EB8(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0A8400(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0A8400(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0A8400(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0A7D00(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001CF57C == 0)
        return;
    func_0A3220(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001CF57C));
    func_0A3220(460, 10, 476, 110, WithAlpha(0, D_001CF57C));
    fill = (int)(D_001CF55C * 100.0f / D_001CF568);
    if (D_001CF558)
        func_0A3220(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001CF57C));
    else
        func_0A32B0(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_09FA10(WithAlpha(0xFFFFFF, D_001CF57C));
    whole = (int)D_001CF560;
    sprintf(D_002F8C50, D_001E4738, (int)((D_001CF560 - whole) * 100.0f));
    func_0A11D0(461, 126, D_002F8C50, 7.799999713897705f, 0.65f, 0.65f);
    func_0A08C8(457, 126, D_001E4740, 0.65f, 0.65f);
    sprintf(D_002F8C50, D_001E4748, whole);
    length = strlen(D_002F8C50);
    func_0A11D0(457 - (int)(length * 1.5f * 12.0f), 130, D_002F8C50, 18.0f, 1.5f, 1.5f);
    name = func_123C28(D_001E4760[D_001CF564]);
    if (name) {
        func_09FA10(WithAlpha(D_001E4770[D_001CF564], D_001CF57C));
        func_0A08C8(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0A3220(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001CF57C));
    func_0A3220(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001CF57C));
    func_0A3220(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001CF57C));
    func_0A3220(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001CF57C));
    alpha = (int)(D_001CF57C * 0.5f);
    if (D_001CF580 != 0xFFFFFFFF) {
        if (func_027F60(4)) {
            int width = func_09AA30(D_001CF580);
            int height = func_09AA60(D_001CF580);

            func_0A3C98(D_001CF580, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0A3EB8(D_001CF580, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_002F8D60, D_001E4780, i, alpha);
    DrawMarker(&D_001CF570, 0xFFFFFF, alpha);
}
