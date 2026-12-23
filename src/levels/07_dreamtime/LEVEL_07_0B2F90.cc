/* RAC5 role
 * Symbol: func_0B2F90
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
 * Evidence: func_1354B0 returns a localized text for an identifier from
 *   D_002262E0, func_0AE4B0 and func_0AE540 fill rectangles, and func_0B3620
 *   receives the x and z of the three positions in D_0033D220 and of
 *   D_00210470, which fits markers on a map. D_0021045C is divided by
 *   D_00210468 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B2F90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B2F90 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_00210458;
extern float D_0021045C;
extern float D_00210460;
extern int D_00210464;
extern float D_00210468;
extern Vec3 D_00210470;
extern int D_0021047C;
extern unsigned int D_00210480;
extern char D_002262B8[];
extern char D_002262C0[];
extern char D_002262C8[];
extern int D_002262E0[];
extern unsigned int D_002262F0[];
extern unsigned int D_00226300[];
extern char D_0033D110[];
extern Vec3 D_0033D220[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0AE4B0(short x, short y, short right, short bottom, unsigned int color);
extern void func_0AE540(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0AACA0(int color);
extern void func_0AC460(short x, short y, const char *text, float advance, float width, float height);
extern void func_0ABB58(short x, short y, const char *text, float width, float height);
extern int func_1354B0(int id);
extern int func_02A730(unsigned int bit);
extern int func_0A5CF0(unsigned int texture);
extern int func_0A5D20(unsigned int texture);
extern void func_0AEF28(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0AF148(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0B3620(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0B3620(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0B3620(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0B2F90(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_0021047C == 0)
        return;
    func_0AE4B0(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_0021047C));
    func_0AE4B0(460, 10, 476, 110, WithAlpha(0, D_0021047C));
    fill = (int)(D_0021045C * 100.0f / D_00210468);
    if (D_00210458)
        func_0AE4B0(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_0021047C));
    else
        func_0AE540(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0AACA0(WithAlpha(0xFFFFFF, D_0021047C));
    whole = (int)D_00210460;
    sprintf(D_0033D110, D_002262B8, (int)((D_00210460 - whole) * 100.0f));
    func_0AC460(461, 126, D_0033D110, 7.799999713897705f, 0.65f, 0.65f);
    func_0ABB58(457, 126, D_002262C0, 0.65f, 0.65f);
    sprintf(D_0033D110, D_002262C8, whole);
    length = strlen(D_0033D110);
    func_0AC460(457 - (int)(length * 1.5f * 12.0f), 130, D_0033D110, 18.0f, 1.5f, 1.5f);
    name = func_1354B0(D_002262E0[D_00210464]);
    if (name) {
        func_0AACA0(WithAlpha(D_002262F0[D_00210464], D_0021047C));
        func_0ABB58(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0AE4B0(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_0021047C));
    func_0AE4B0(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_0021047C));
    func_0AE4B0(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_0021047C));
    func_0AE4B0(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_0021047C));
    alpha = (int)(D_0021047C * 0.5f);
    if (D_00210480 != 0xFFFFFFFF) {
        if (func_02A730(4)) {
            int width = func_0A5CF0(D_00210480);
            int height = func_0A5D20(D_00210480);

            func_0AEF28(D_00210480, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0AF148(D_00210480, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_0033D220, D_00226300, i, alpha);
    DrawMarker(&D_00210470, 0xFFFFFF, alpha);
}
