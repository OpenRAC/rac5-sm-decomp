/* RAC5 role
 * Symbol: func_09F5A0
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
 * Evidence: func_109980 returns a localized text for an identifier from
 *   D_0016EA60, func_09AAC0 and func_09AB50 fill rectangles, and func_09FCA0
 *   receives the x and z of the three positions in D_0027D4E0 and of
 *   D_0015B4F0, which fits markers on a map. D_0015B4DC is divided by
 *   D_0015B4E8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x09F5A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x09F5A0 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_0015B4D8;
extern float D_0015B4DC;
extern float D_0015B4E0;
extern int D_0015B4E4;
extern float D_0015B4E8;
extern Vec3 D_0015B4F0;
extern int D_0015B4FC;
extern unsigned int D_0015B500;
extern char D_0016EA38[];
extern char D_0016EA40[];
extern char D_0016EA48[];
extern int D_0016EA60[];
extern unsigned int D_0016EA70[];
extern unsigned int D_0016EA80[];
extern char D_0027D3D0[];
extern Vec3 D_0027D4E0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_09AAC0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09AB50(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0972B0(int color);
extern void func_098A70(short x, short y, const char *text, float advance, float width, float height);
extern void func_098168(short x, short y, const char *text, float width, float height);
extern int func_109980(int id);
extern int func_024988(unsigned int bit);
extern int func_092300(unsigned int texture);
extern int func_092330(unsigned int texture);
extern void func_09B538(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_09B758(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_09FCA0(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_09FCA0(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_09FCA0(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_09F5A0(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0015B4FC == 0)
        return;
    func_09AAC0(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0015B4FC));
    func_09AAC0(460, 10, 476, 110, WithAlpha(0, D_0015B4FC));
    fill = (int)(D_0015B4DC * 100.0f / D_0015B4E8);
    if (D_0015B4D8)
        func_09AAC0(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0015B4FC));
    else
        func_09AB50(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0972B0(WithAlpha(0xFFFFFF, D_0015B4FC));
    whole = (int)D_0015B4E0;
    sprintf(D_0027D3D0, D_0016EA38, (int)((D_0015B4E0 - whole) * 100.0f));
    func_098A70(461, 126, D_0027D3D0, 7.799999713897705f, 0.65f, 0.65f);
    func_098168(457, 126, D_0016EA40, 0.65f, 0.65f);
    sprintf(D_0027D3D0, D_0016EA48, whole);
    length = strlen(D_0027D3D0);
    func_098A70(457 - (int)(length * 1.5f * 12.0f), 130, D_0027D3D0, 18.0f, 1.5f, 1.5f);
    name = func_109980(D_0016EA60[D_0015B4E4]);
    if (name) {
        func_0972B0(WithAlpha(D_0016EA70[D_0015B4E4], D_0015B4FC));
        func_098168(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_09AAC0(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0015B4FC));
    func_09AAC0(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0015B4FC));
    func_09AAC0(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0015B4FC));
    func_09AAC0(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0015B4FC));
    alpha = (int)(D_0015B4FC * 0.5f);
    if (D_0015B500 != 0xFFFFFFFF) {
        if (func_024988(4)) {
            int width = func_092300(D_0015B500);
            int height = func_092330(D_0015B500);

            func_09B538(D_0015B500, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_09B758(D_0015B500, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_0027D4E0, D_0016EA80, i, alpha);
    DrawMarker(&D_0015B4F0, 0xFFFFFF, alpha);
}
