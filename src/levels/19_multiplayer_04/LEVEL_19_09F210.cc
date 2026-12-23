/* RAC5 role
 * Symbol: func_09F210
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
 * Evidence: func_10F9D0 returns a localized text for an identifier from
 *   D_001C7510, func_09A430 and func_09A4C0 fill rectangles, and func_09F818
 *   receives the x and z of the three positions in D_00275DB0 and of
 *   D_001AB330, which fits markers on a map. D_001AB31C is divided by
 *   D_001AB328 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x09F210; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x09F210 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001AB318;
extern float D_001AB31C;
extern float D_001AB320;
extern int D_001AB324;
extern float D_001AB328;
extern Vec3 D_001AB330;
extern int D_001AB33C;
extern unsigned int D_001AB340;
extern char D_001C74E8[];
extern char D_001C74F0[];
extern char D_001C74F8[];
extern int D_001C7510[];
extern unsigned int D_001C7520[];
extern unsigned int D_001C7530[];
extern char D_00275CA0[];
extern Vec3 D_00275DB0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_09A430(short x, short y, short right, short bottom, unsigned int color);
extern void func_09A4C0(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_096BF0(int color);
extern void func_0983E0(short x, short y, const char *text, float advance, float width, float height);
extern void func_097AD8(short x, short y, const char *text, float width, float height);
extern int func_10F9D0(int id);
extern int func_0279E0(unsigned int bit);
extern int func_0926F0(unsigned int texture);
extern int func_092720(unsigned int texture);
extern void func_09AEA8(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_09B0C8(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_09F818(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_09F818(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_09F818(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_09F210(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001AB33C == 0)
        return;
    func_09A430(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001AB33C));
    func_09A430(460, 10, 476, 110, WithAlpha(0, D_001AB33C));
    fill = (int)(D_001AB31C * 100.0f / D_001AB328);
    if (D_001AB318)
        func_09A430(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001AB33C));
    else
        func_09A4C0(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_096BF0(WithAlpha(0xFFFFFF, D_001AB33C));
    whole = (int)D_001AB320;
    sprintf(D_00275CA0, D_001C74E8, (int)((D_001AB320 - whole) * 100.0f));
    func_0983E0(461, 126, D_00275CA0, 7.799999713897705f, 0.65f, 0.65f);
    func_097AD8(457, 126, D_001C74F0, 0.65f, 0.65f);
    sprintf(D_00275CA0, D_001C74F8, whole);
    length = strlen(D_00275CA0);
    func_0983E0(457 - (int)(length * 1.5f * 12.0f), 130, D_00275CA0, 18.0f, 1.5f, 1.5f);
    name = func_10F9D0(D_001C7510[D_001AB324]);
    if (name) {
        func_096BF0(WithAlpha(D_001C7520[D_001AB324], D_001AB33C));
        func_097AD8(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_09A430(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001AB33C));
    func_09A430(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001AB33C));
    func_09A430(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001AB33C));
    func_09A430(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001AB33C));
    alpha = (int)(D_001AB33C * 0.5f);
    if (D_001AB340 != 0xFFFFFFFF) {
        if (func_0279E0(4)) {
            int width = func_0926F0(D_001AB340);
            int height = func_092720(D_001AB340);

            func_09AEA8(D_001AB340, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_09B0C8(D_001AB340, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00275DB0, D_001C7530, i, alpha);
    DrawMarker(&D_001AB330, 0xFFFFFF, alpha);
}
