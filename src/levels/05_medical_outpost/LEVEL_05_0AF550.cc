/* RAC5 role
 * Symbol: func_0AF550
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
 * Evidence: func_12DE28 returns a localized text for an identifier from
 *   D_002004E0, func_0AAA70 and func_0AAB00 fill rectangles, and func_0AFBE0
 *   receives the x and z of the three positions in D_003137E0 and of
 *   D_001EB4F0, which fits markers on a map. D_001EB4DC is divided by
 *   D_001EB4E8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0AF550; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0AF550 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001EB4D8;
extern float D_001EB4DC;
extern float D_001EB4E0;
extern int D_001EB4E4;
extern float D_001EB4E8;
extern Vec3 D_001EB4F0;
extern int D_001EB4FC;
extern unsigned int D_001EB500;
extern char D_002004B8[];
extern char D_002004C0[];
extern char D_002004C8[];
extern int D_002004E0[];
extern unsigned int D_002004F0[];
extern unsigned int D_00200500[];
extern char D_003136D0[];
extern Vec3 D_003137E0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AAA70(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AAB00(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A7260(int color);
extern void func_0A8A20(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A8118(short x, short y, const char *text, float width, float height);
extern int func_12DE28(int id);
extern int func_029068(unsigned int bit);
extern int func_0A22B0(unsigned int texture);
extern int func_0A22E0(unsigned int texture);
extern void func_0AB4E8(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0AB708(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0AFBE0(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0AFBE0(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0AFBE0(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0AF550(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001EB4FC == 0)
        return;
    func_0AAA70(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001EB4FC));
    func_0AAA70(460, 10, 476, 110, WithAlpha(0, D_001EB4FC));
    fill = (int)(D_001EB4DC * 100.0f / D_001EB4E8);
    if (D_001EB4D8)
        func_0AAA70(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001EB4FC));
    else
        func_0AAB00(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A7260(WithAlpha(0xFFFFFF, D_001EB4FC));
    whole = (int)D_001EB4E0;
    sprintf(D_003136D0, D_002004B8, (int)((D_001EB4E0 - whole) * 100.0f));
    func_0A8A20(461, 126, D_003136D0, 7.799999713897705f, 0.65f, 0.65f);
    func_0A8118(457, 126, D_002004C0, 0.65f, 0.65f);
    sprintf(D_003136D0, D_002004C8, whole);
    length = strlen(D_003136D0);
    func_0A8A20(457 - (int)(length * 1.5f * 12.0f), 130, D_003136D0, 18.0f, 1.5f, 1.5f);
    name = func_12DE28(D_002004E0[D_001EB4E4]);
    if (name) {
        func_0A7260(WithAlpha(D_002004F0[D_001EB4E4], D_001EB4FC));
        func_0A8118(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0AAA70(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001EB4FC));
    func_0AAA70(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001EB4FC));
    func_0AAA70(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001EB4FC));
    func_0AAA70(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001EB4FC));
    alpha = (int)(D_001EB4FC * 0.5f);
    if (D_001EB500 != 0xFFFFFFFF) {
        if (func_029068(4)) {
            int width = func_0A22B0(D_001EB500);
            int height = func_0A22E0(D_001EB500);

            func_0AB4E8(D_001EB500, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0AB708(D_001EB500, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_003137E0, D_00200500, i, alpha);
    DrawMarker(&D_001EB4F0, 0xFFFFFF, alpha);
}
