/* RAC5 role
 * Symbol: func_0BB8C8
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
 * Evidence: func_1439E8 returns a localized text for an identifier from
 *   D_0025B260, func_0B6DE8 and func_0B6E78 fill rectangles, and func_0BBF58
 *   receives the x and z of the three positions in D_00376BA0 and of
 *   D_00245030, which fits markers on a map. D_0024501C is divided by
 *   D_00245028 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BB8C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BB8C8 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_00245018;
extern float D_0024501C;
extern float D_00245020;
extern int D_00245024;
extern float D_00245028;
extern Vec3 D_00245030;
extern int D_0024503C;
extern unsigned int D_00245040;
extern char D_0025B238[];
extern char D_0025B240[];
extern char D_0025B248[];
extern int D_0025B260[];
extern unsigned int D_0025B270[];
extern unsigned int D_0025B280[];
extern char D_00376A90[];
extern Vec3 D_00376BA0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0B6DE8(short x, short y, short right, short bottom, unsigned int color);
extern void func_0B6E78(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0B35D8(int color);
extern void func_0B4D98(short x, short y, const char *text, float advance, float width, float height);
extern void func_0B4490(short x, short y, const char *text, float width, float height);
extern int func_1439E8(int id);
extern int func_02A968(unsigned int bit);
extern int func_0AE5E8(unsigned int texture);
extern int func_0AE618(unsigned int texture);
extern void func_0B7860(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0B7A80(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0BBF58(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0BBF58(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0BBF58(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0BB8C8(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0024503C == 0)
        return;
    func_0B6DE8(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0024503C));
    func_0B6DE8(460, 10, 476, 110, WithAlpha(0, D_0024503C));
    fill = (int)(D_0024501C * 100.0f / D_00245028);
    if (D_00245018)
        func_0B6DE8(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0024503C));
    else
        func_0B6E78(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0B35D8(WithAlpha(0xFFFFFF, D_0024503C));
    whole = (int)D_00245020;
    sprintf(D_00376A90, D_0025B238, (int)((D_00245020 - whole) * 100.0f));
    func_0B4D98(461, 126, D_00376A90, 7.799999713897705f, 0.65f, 0.65f);
    func_0B4490(457, 126, D_0025B240, 0.65f, 0.65f);
    sprintf(D_00376A90, D_0025B248, whole);
    length = strlen(D_00376A90);
    func_0B4D98(457 - (int)(length * 1.5f * 12.0f), 130, D_00376A90, 18.0f, 1.5f, 1.5f);
    name = func_1439E8(D_0025B260[D_00245024]);
    if (name) {
        func_0B35D8(WithAlpha(D_0025B270[D_00245024], D_0024503C));
        func_0B4490(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0B6DE8(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0024503C));
    func_0B6DE8(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0024503C));
    func_0B6DE8(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0024503C));
    func_0B6DE8(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0024503C));
    alpha = (int)(D_0024503C * 0.5f);
    if (D_00245040 != 0xFFFFFFFF) {
        if (func_02A968(4)) {
            int width = func_0AE5E8(D_00245040);
            int height = func_0AE618(D_00245040);

            func_0B7860(D_00245040, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0B7A80(D_00245040, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00376BA0, D_0025B280, i, alpha);
    DrawMarker(&D_00245030, 0xFFFFFF, alpha);
}
