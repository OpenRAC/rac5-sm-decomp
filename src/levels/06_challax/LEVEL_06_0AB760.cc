/* RAC5 role
 * Symbol: func_0AB760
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
 * Evidence: func_128B80 returns a localized text for an identifier from
 *   D_00200460, func_0A6C80 and func_0A6D10 fill rectangles, and func_0ABDF0
 *   receives the x and z of the three positions in D_003146A0 and of
 *   D_001EB070, which fits markers on a map. D_001EB05C is divided by
 *   D_001EB068 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0AB760; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0AB760 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001EB058;
extern float D_001EB05C;
extern float D_001EB060;
extern int D_001EB064;
extern float D_001EB068;
extern Vec3 D_001EB070;
extern int D_001EB07C;
extern unsigned int D_001EB080;
extern char D_00200438[];
extern char D_00200440[];
extern char D_00200448[];
extern int D_00200460[];
extern unsigned int D_00200470[];
extern unsigned int D_00200480[];
extern char D_00314590[];
extern Vec3 D_003146A0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A6C80(short x, short y, short right, short bottom, unsigned int color);
extern void func_0A6D10(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A3470(int color);
extern void func_0A4C30(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A4328(short x, short y, const char *text, float width, float height);
extern int func_128B80(int id);
extern int func_0287D8(unsigned int bit);
extern int func_09E4C0(unsigned int texture);
extern int func_09E4F0(unsigned int texture);
extern void func_0A76F8(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0A7918(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0ABDF0(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0ABDF0(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0ABDF0(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0AB760(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001EB07C == 0)
        return;
    func_0A6C80(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001EB07C));
    func_0A6C80(460, 10, 476, 110, WithAlpha(0, D_001EB07C));
    fill = (int)(D_001EB05C * 100.0f / D_001EB068);
    if (D_001EB058)
        func_0A6C80(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001EB07C));
    else
        func_0A6D10(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A3470(WithAlpha(0xFFFFFF, D_001EB07C));
    whole = (int)D_001EB060;
    sprintf(D_00314590, D_00200438, (int)((D_001EB060 - whole) * 100.0f));
    func_0A4C30(461, 126, D_00314590, 7.799999713897705f, 0.65f, 0.65f);
    func_0A4328(457, 126, D_00200440, 0.65f, 0.65f);
    sprintf(D_00314590, D_00200448, whole);
    length = strlen(D_00314590);
    func_0A4C30(457 - (int)(length * 1.5f * 12.0f), 130, D_00314590, 18.0f, 1.5f, 1.5f);
    name = func_128B80(D_00200460[D_001EB064]);
    if (name) {
        func_0A3470(WithAlpha(D_00200470[D_001EB064], D_001EB07C));
        func_0A4328(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0A6C80(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001EB07C));
    func_0A6C80(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001EB07C));
    func_0A6C80(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001EB07C));
    func_0A6C80(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001EB07C));
    alpha = (int)(D_001EB07C * 0.5f);
    if (D_001EB080 != 0xFFFFFFFF) {
        if (func_0287D8(4)) {
            int width = func_09E4C0(D_001EB080);
            int height = func_09E4F0(D_001EB080);

            func_0A76F8(D_001EB080, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0A7918(D_001EB080, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_003146A0, D_00200480, i, alpha);
    DrawMarker(&D_001EB070, 0xFFFFFF, alpha);
}
