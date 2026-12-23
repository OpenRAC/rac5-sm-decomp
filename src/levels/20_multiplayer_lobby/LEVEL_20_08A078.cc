/* RAC5 role
 * Symbol: func_08A078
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
 * Evidence: func_0E2118 returns a localized text for an identifier from
 *   D_00127390, func_085298 and func_085328 fill rectangles, and func_08A680
 *   receives the x and z of the three positions in D_00199470 and of
 *   D_0010C890, which fits markers on a map. D_0010C87C is divided by
 *   D_0010C888 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08A078; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08A078 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_0010C878;
extern float D_0010C87C;
extern float D_0010C880;
extern int D_0010C884;
extern float D_0010C888;
extern Vec3 D_0010C890;
extern int D_0010C89C;
extern unsigned int D_0010C8A0;
extern char D_00127368[];
extern char D_00127370[];
extern char D_00127378[];
extern int D_00127390[];
extern unsigned int D_001273A0[];
extern unsigned int D_001273B0[];
extern char D_00199360[];
extern Vec3 D_00199470[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_085298(short x, short y, short right, short bottom, unsigned int color);
extern void func_085328(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_081A58(int color);
extern void func_083248(short x, short y, const char *text, float advance, float width, float height);
extern void func_082940(short x, short y, const char *text, float width, float height);
extern int func_0E2118(int id);
extern int func_024940(unsigned int bit);
extern int func_07D558(unsigned int texture);
extern int func_07D588(unsigned int texture);
extern void func_085D10(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_085F30(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_08A680(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_08A680(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_08A680(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_08A078(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0010C89C == 0)
        return;
    func_085298(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0010C89C));
    func_085298(460, 10, 476, 110, WithAlpha(0, D_0010C89C));
    fill = (int)(D_0010C87C * 100.0f / D_0010C888);
    if (D_0010C878)
        func_085298(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0010C89C));
    else
        func_085328(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_081A58(WithAlpha(0xFFFFFF, D_0010C89C));
    whole = (int)D_0010C880;
    sprintf(D_00199360, D_00127368, (int)((D_0010C880 - whole) * 100.0f));
    func_083248(461, 126, D_00199360, 7.799999713897705f, 0.65f, 0.65f);
    func_082940(457, 126, D_00127370, 0.65f, 0.65f);
    sprintf(D_00199360, D_00127378, whole);
    length = strlen(D_00199360);
    func_083248(457 - (int)(length * 1.5f * 12.0f), 130, D_00199360, 18.0f, 1.5f, 1.5f);
    name = func_0E2118(D_00127390[D_0010C884]);
    if (name) {
        func_081A58(WithAlpha(D_001273A0[D_0010C884], D_0010C89C));
        func_082940(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_085298(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0010C89C));
    func_085298(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0010C89C));
    func_085298(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0010C89C));
    func_085298(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0010C89C));
    alpha = (int)(D_0010C89C * 0.5f);
    if (D_0010C8A0 != 0xFFFFFFFF) {
        if (func_024940(4)) {
            int width = func_07D558(D_0010C8A0);
            int height = func_07D588(D_0010C8A0);

            func_085D10(D_0010C8A0, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_085F30(D_0010C8A0, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00199470, D_001273B0, i, alpha);
    DrawMarker(&D_0010C890, 0xFFFFFF, alpha);
}
