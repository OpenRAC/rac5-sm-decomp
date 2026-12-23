/* RAC5 role
 * Symbol: func_091858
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
 * Evidence: func_0F1378 returns a localized text for an identifier from
 *   D_00165D60, func_08CD78 and func_08CE08 fill rectangles, and func_091EE8
 *   receives the x and z of the three positions in D_0023F960 and of
 *   D_00150DF0, which fits markers on a map. D_00150DDC is divided by
 *   D_00150DE8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x091858, LEVEL_21.REL + 0x091858; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x091858 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_00150DD8;
extern float D_00150DDC;
extern float D_00150DE0;
extern int D_00150DE4;
extern float D_00150DE8;
extern Vec3 D_00150DF0;
extern int D_00150DFC;
extern unsigned int D_00150E00;
extern char D_00165D38[];
extern char D_00165D40[];
extern char D_00165D48[];
extern int D_00165D60[];
extern unsigned int D_00165D70[];
extern unsigned int D_00165D80[];
extern char D_0023F850[];
extern Vec3 D_0023F960[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_08CD78(short x, short y, short right, short bottom, unsigned int color);
extern void func_08CE08(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_089568(int color);
extern void func_08AD28(short x, short y, const char *text, float advance, float width, float height);
extern void func_08A420(short x, short y, const char *text, float width, float height);
extern int func_0F1378(int id);
extern int func_023BC8(unsigned int bit);
extern int func_0845E8(unsigned int texture);
extern int func_084618(unsigned int texture);
extern void func_08D7F0(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_08DA10(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_091EE8(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_091EE8(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_091EE8(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_091858(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_00150DFC == 0)
        return;
    func_08CD78(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_00150DFC));
    func_08CD78(460, 10, 476, 110, WithAlpha(0, D_00150DFC));
    fill = (int)(D_00150DDC * 100.0f / D_00150DE8);
    if (D_00150DD8)
        func_08CD78(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_00150DFC));
    else
        func_08CE08(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_089568(WithAlpha(0xFFFFFF, D_00150DFC));
    whole = (int)D_00150DE0;
    sprintf(D_0023F850, D_00165D38, (int)((D_00150DE0 - whole) * 100.0f));
    func_08AD28(461, 126, D_0023F850, 7.799999713897705f, 0.65f, 0.65f);
    func_08A420(457, 126, D_00165D40, 0.65f, 0.65f);
    sprintf(D_0023F850, D_00165D48, whole);
    length = strlen(D_0023F850);
    func_08AD28(457 - (int)(length * 1.5f * 12.0f), 130, D_0023F850, 18.0f, 1.5f, 1.5f);
    name = func_0F1378(D_00165D60[D_00150DE4]);
    if (name) {
        func_089568(WithAlpha(D_00165D70[D_00150DE4], D_00150DFC));
        func_08A420(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_08CD78(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_00150DFC));
    func_08CD78(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_00150DFC));
    func_08CD78(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_00150DFC));
    func_08CD78(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_00150DFC));
    alpha = (int)(D_00150DFC * 0.5f);
    if (D_00150E00 != 0xFFFFFFFF) {
        if (func_023BC8(4)) {
            int width = func_0845E8(D_00150E00);
            int height = func_084618(D_00150E00);

            func_08D7F0(D_00150E00, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_08DA10(D_00150E00, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_0023F960, D_00165D80, i, alpha);
    DrawMarker(&D_00150DF0, 0xFFFFFF, alpha);
}
