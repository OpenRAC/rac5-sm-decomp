/* RAC5 role
 * Symbol: func_09E990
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
 * Evidence: func_10DFE0 returns a localized text for an identifier from
 *   D_001C7890, func_099BB0 and func_099C40 fill rectangles, and func_09EF98
 *   receives the x and z of the three positions in D_00275FB0 and of
 *   D_001AB630, which fits markers on a map. D_001AB61C is divided by
 *   D_001AB628 for the gauge height. What the measured value is in the game is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x09E990; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x09E990 */
extern "C" {
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern unsigned char D_001AB618;
extern float D_001AB61C;
extern float D_001AB620;
extern int D_001AB624;
extern float D_001AB628;
extern Vec3 D_001AB630;
extern int D_001AB63C;
extern unsigned int D_001AB640;
extern char D_001C7868[];
extern char D_001C7870[];
extern char D_001C7878[];
extern int D_001C7890[];
extern unsigned int D_001C78A0[];
extern unsigned int D_001C78B0[];
extern char D_00275EA0[];
extern Vec3 D_00275FB0[];

extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *text);
extern void func_099BB0(short x, short y, short right, short bottom, unsigned int color);
extern void func_099C40(short left, short top, short right, short bottom, float scale_x, float scale_y, float scale_z, unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3);
extern void func_096370(int color);
extern void func_097B60(short x, short y, const char *text, float advance, float width, float height);
extern void func_097258(short x, short y, const char *text, float width, float height);
extern int func_10DFE0(int id);
extern int func_0273E8(unsigned int bit);
extern int func_091E70(unsigned int texture);
extern int func_091EA0(unsigned int texture);
extern void func_09A628(unsigned int texture, short x0, short y0, short x1, short y1, int u0, int v0, int u1, int v1, unsigned int color);
extern void func_09A848(unsigned int texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void func_09EF98(unsigned int color, float x, float z);
}

static inline unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static inline void DrawMarker(Vec3 *position, unsigned int color, unsigned char alpha)
{
    func_09EF98(WithAlpha(color, alpha), position->x, position->z);
}

static inline void DrawMarkerAt(Vec3 *positions, unsigned int *colors, int index, unsigned char alpha)
{
    func_09EF98(WithAlpha(colors[index], alpha), positions[index].x, positions[index].z);
}

struct Scope {
    Scope() {}
    ~Scope() {}
};

extern "C" void func_09E990(void)
{
    Scope scope; /* unused; the retail frame reserves these 4 bytes */
    int fill;
    int whole;
    int name;
    unsigned char alpha;
    float length;
    int i;

    if (D_001AB63C == 0)
        return;
    func_099BB0(458, 8, 478, 112, WithAlpha(0x0AEEFF, D_001AB63C));
    func_099BB0(460, 10, 476, 110, WithAlpha(0, D_001AB63C));
    fill = (int)(D_001AB61C * 100.0f / D_001AB628);
    if (D_001AB618)
        func_099BB0(460, 110 - fill, 476, 110, WithAlpha(0xFF8000, D_001AB63C));
    else
        func_099C40(460, 110 - fill, 476, 110, 1.0f, 1.0f, 0.0f, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF);
    func_096370(WithAlpha(0xFFFFFF, D_001AB63C));
    whole = (int)D_001AB620;
    sprintf(D_00275EA0, D_001C7868, (int)((D_001AB620 - whole) * 100.0f));
    func_097B60(461, 126, D_00275EA0, 7.799999713897705f, 0.65f, 0.65f);
    func_097258(457, 126, D_001C7870, 0.65f, 0.65f);
    sprintf(D_00275EA0, D_001C7878, whole);
    length = strlen(D_00275EA0);
    func_097B60(457 - (int)(length * 1.5f * 12.0f), 130, D_00275EA0, 18.0f, 1.5f, 1.5f);
    name = func_10DFE0(D_001C7890[D_001AB624]);
    if (name) {
        func_096370(WithAlpha(D_001C78A0[D_001AB624], D_001AB63C));
        func_097258(8, 130, (const char *)name, 1.5f, 1.5f);
    }
    func_099BB0(2, 8, 106, 10, WithAlpha(0x0AEEFF, D_001AB63C));
    func_099BB0(2, 10, 4, 110, WithAlpha(0x0AEEFF, D_001AB63C));
    func_099BB0(104, 10, 106, 110, WithAlpha(0x0AEEFF, D_001AB63C));
    func_099BB0(2, 110, 106, 112, WithAlpha(0x0AEEFF, D_001AB63C));
    alpha = (int)(D_001AB63C * 0.5f);
    if (D_001AB640 != 0xFFFFFFFF) {
        if (func_0273E8(4)) {
            int width = func_091E70(D_001AB640);
            int height = func_091EA0(D_001AB640);

            func_09A628(D_001AB640, 4, 10, 104, 110, width, 0, 0, height, WithAlpha(0xFFFFFF, alpha));
        } else {
            func_09A848(D_001AB640, 4, 10, 104, 110, WithAlpha(0xFFFFFF, alpha));
        }
    }
    for (i = 0; i < 3; i++)
        DrawMarkerAt(D_00275FB0, D_001C78B0, i, alpha);
    DrawMarker(&D_001AB630, 0xFFFFFF, alpha);
}
