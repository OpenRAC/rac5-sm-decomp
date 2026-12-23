/* RAC5 role
 * Symbol: func_09F980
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
 * Evidence: func_10F330 returns a localized text for an identifier from
 *   D_001C6310, func_09ABA0 and func_09AC30 fill rectangles, and func_09FF88
 *   receives the x and z of the three positions in D_00275C30 and of
 *   D_001AA1B0, which fits markers on a map. D_001AA19C is divided by
 *   D_001AA1A8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x09F980; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x09F980 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001AA198;
extern float D_001AA19C;
extern float D_001AA1A0;
extern int D_001AA1A4;
extern float D_001AA1A8;
extern Vec3 D_001AA1B0;
extern int D_001AA1BC;
extern unsigned int D_001AA1C0;
extern char D_001C62E8[];
extern char D_001C62F0[];
extern char D_001C62F8[];
extern int D_001C6310[];
extern unsigned int D_001C6320[];
extern unsigned int D_001C6330[];
extern char D_00275B20[];
extern Vec3 D_00275C30[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_09ABA0(short x, short y, short right, short bottom, unsigned int color);
extern void func_09AC30(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_097360(int color);
extern void func_098B50(short x, short y, const char *text, float advance, float width, float height);
extern void func_098248(short x, short y, const char *text, float width, float height);
extern int func_10F330(int id);
extern int func_027E38(unsigned int bit);
extern int func_092E60(unsigned int texture);
extern int func_092E90(unsigned int texture);
extern void func_09B618(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_09B838(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_09FF88(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_09FF88(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_09FF88(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_09F980(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001AA1BC == 0)
        return;
    func_09ABA0(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001AA1BC));
    func_09ABA0(460, 10, 476, 110, WithAlpha(0, D_001AA1BC));
    fill = (int)(D_001AA19C * 100.0f / D_001AA1A8);
    if (D_001AA198)
        func_09ABA0(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001AA1BC));
    else
        func_09AC30(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_097360(WithAlpha(0xFFFFFF, D_001AA1BC));
    whole = (int)D_001AA1A0;
    sprintf(D_00275B20, D_001C62E8, (int)((D_001AA1A0 - whole) * 100.0f));
    func_098B50(461, 126, D_00275B20, 7.799999713897705f, 0.65f, 0.65f);
    func_098248(457, 126, D_001C62F0, 0.65f, 0.65f);
    sprintf(D_00275B20, D_001C62F8, whole);
    length = strlen(D_00275B20);
    func_098B50(457 - (int)(length * 1.5f * 12.0f), 130, D_00275B20, 18.0f, 1.5f, 1.5f);
    name = func_10F330(D_001C6310[D_001AA1A4]);
    if (name) {
        func_097360(WithAlpha(D_001C6320[D_001AA1A4], D_001AA1BC));
        func_098248(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_09ABA0(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001AA1BC));
    func_09ABA0(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001AA1BC));
    func_09ABA0(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001AA1BC));
    func_09ABA0(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001AA1BC));
    alpha = (int)(D_001AA1BC * 0.5f);
    if (D_001AA1C0 != 0xFFFFFFFF) {
        if (func_027E38(4)) {
            int width = func_092E60(D_001AA1C0);
            int height = func_092E90(D_001AA1C0);

            func_09B618(D_001AA1C0, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_09B838(D_001AA1C0, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00275C30, D_001C6330, i, alpha);
    DrawMarker(&D_001AA1B0, 0xFFFFFF, alpha);
}
