/* RAC5 role
 * Symbol: func_0AA808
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
 * Evidence: func_127FB0 returns a localized text for an identifier from
 *   D_001E2360, func_0A5D28 and func_0A5DB8 fill rectangles, and func_0AAE98
 *   receives the x and z of the three positions in D_002F37E0 and of
 *   D_001CCDF0, which fits markers on a map. D_001CCDDC is divided by
 *   D_001CCDE8 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0AA808; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0AA808 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001CCDD8;
extern float D_001CCDDC;
extern float D_001CCDE0;
extern int D_001CCDE4;
extern float D_001CCDE8;
extern Vec3 D_001CCDF0;
extern int D_001CCDFC;
extern unsigned int D_001CCE00;
extern char D_001E2338[];
extern char D_001E2340[];
extern char D_001E2348[];
extern int D_001E2360[];
extern unsigned int D_001E2370[];
extern unsigned int D_001E2380[];
extern char D_002F36D0[];
extern Vec3 D_002F37E0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_0A5D28(short x, short y, short right, short bottom, unsigned int color);
extern void func_0A5DB8(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_0A2518(int color);
extern void func_0A3CD8(short x, short y, const char *text, float advance, float width, float height);
extern void func_0A33D0(short x, short y, const char *text, float width, float height);
extern int func_127FB0(int id);
extern int func_027930(unsigned int bit);
extern int func_09D568(unsigned int texture);
extern int func_09D598(unsigned int texture);
extern void func_0A67A0(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_0A69C0(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_0AAE98(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_0AAE98(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_0AAE98(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_0AA808(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001CCDFC == 0)
        return;
    func_0A5D28(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001CCDFC));
    func_0A5D28(460, 10, 476, 110, WithAlpha(0, D_001CCDFC));
    fill = (int)(D_001CCDDC * 100.0f / D_001CCDE8);
    if (D_001CCDD8)
        func_0A5D28(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001CCDFC));
    else
        func_0A5DB8(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_0A2518(WithAlpha(0xFFFFFF, D_001CCDFC));
    whole = (int)D_001CCDE0;
    sprintf(D_002F36D0, D_001E2338, (int)((D_001CCDE0 - whole) * 100.0f));
    func_0A3CD8(461, 126, D_002F36D0, 7.799999713897705f, 0.65f, 0.65f);
    func_0A33D0(457, 126, D_001E2340, 0.65f, 0.65f);
    sprintf(D_002F36D0, D_001E2348, whole);
    length = strlen(D_002F36D0);
    func_0A3CD8(457 - (int)(length * 1.5f * 12.0f), 130, D_002F36D0, 18.0f, 1.5f, 1.5f);
    name = func_127FB0(D_001E2360[D_001CCDE4]);
    if (name) {
        func_0A2518(WithAlpha(D_001E2370[D_001CCDE4], D_001CCDFC));
        func_0A33D0(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_0A5D28(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001CCDFC));
    func_0A5D28(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001CCDFC));
    func_0A5D28(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001CCDFC));
    func_0A5D28(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001CCDFC));
    alpha = (int)(D_001CCDFC * 0.5f);
    if (D_001CCE00 != 0xFFFFFFFF) {
        if (func_027930(4)) {
            int width = func_09D568(D_001CCE00);
            int height = func_09D598(D_001CCE00);

            func_0A67A0(D_001CCE00, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_0A69C0(D_001CCE00, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_002F37E0, D_001E2380, i, alpha);
    DrawMarker(&D_001CCDF0, 0xFFFFFF, alpha);
}
