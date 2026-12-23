/* RAC5 role
 * Symbol: func_0B20A8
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
 * Evidence: func_130310 returns a localized text for an identifier from
 *   D_0021A560, func_0AD5C8 and func_0AD658 fill rectangles, and func_0B2738
 *   receives the x and z of the three positions in D_00330D20 and of
 *   D_00205170, which fits markers on a map. D_0020515C is divided by
 *   D_00205168 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B20A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B20A8 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_00205158;
extern float D_0020515C;
extern float D_00205160;
extern int D_00205164;
extern float D_00205168;
extern Vec3 D_00205170;
extern int D_0020517C;
extern unsigned int D_00205180;
extern char D_0021A538[];
extern char D_0021A540[];
extern char D_0021A548[];
extern int D_0021A560[];
extern unsigned int D_0021A570[];
extern unsigned int D_0021A580[];
extern char D_00330C10[];
extern Vec3 D_00330D20[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AD5C8(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AD658(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A9DB8(int color);
extern void func_0AB578(short x, short y, const char *text, float advance, float width, float height);
extern void func_0AAC70(short x, short y, const char *text, float width, float height);
extern int func_130310(int id);
extern int func_02A1C8(unsigned int bit);
extern int func_0A4E08(unsigned int texture);
extern int func_0A4E38(unsigned int texture);
extern void func_0AE040(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0AE260(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B2738(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0B2738(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0B2738(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0B20A8(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0020517C == 0)
        return;
    func_0AD5C8(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0020517C));
    func_0AD5C8(460, 10, 476, 110, WithAlpha(0, D_0020517C));
    fill = (int)(D_0020515C * 100.0f / D_00205168);
    if (D_00205158)
        func_0AD5C8(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0020517C));
    else
        func_0AD658(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A9DB8(WithAlpha(0xFFFFFF, D_0020517C));
    whole = (int)D_00205160;
    sprintf(D_00330C10, D_0021A538, (int)((D_00205160 - whole) * 100.0f));
    func_0AB578(461, 126, D_00330C10, 7.799999713897705f, 0.65f, 0.65f);
    func_0AAC70(457, 126, D_0021A540, 0.65f, 0.65f);
    sprintf(D_00330C10, D_0021A548, whole);
    length = strlen(D_00330C10);
    func_0AB578(457 - (int)(length * 1.5f * 12.0f), 130, D_00330C10, 18.0f, 1.5f, 1.5f);
    name = func_130310(D_0021A560[D_00205164]);
    if (name) {
        func_0A9DB8(WithAlpha(D_0021A570[D_00205164], D_0020517C));
        func_0AAC70(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0AD5C8(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0020517C));
    func_0AD5C8(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0020517C));
    func_0AD5C8(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0020517C));
    func_0AD5C8(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0020517C));
    alpha = (int)(D_0020517C * 0.5f);
    if (D_00205180 != 0xFFFFFFFF) {
        if (func_02A1C8(4)) {
            int width = func_0A4E08(D_00205180);
            int height = func_0A4E38(D_00205180);

            func_0AE040(D_00205180, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0AE260(D_00205180, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00330D20, D_0021A580, i, alpha);
    DrawMarker(&D_00205170, 0xFFFFFF, alpha);
}
