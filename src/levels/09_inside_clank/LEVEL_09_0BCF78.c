/* RAC5 role
 * Symbol: func_0BCF78
 * Name: DrawStatusBars
 * Kind: descriptive
 * Subsystem: HUD / Menu
 * Confidence: high
 * Behavior: Draws a status panel: an opening text, two pieces of screen art,
 *   two bars whose filled width is a record value divided by 255, and four
 *   captions placed by named layout rectangles. Reads two integers and a mode
 *   from the record at D_001DDDAC and returns nothing.
 * Evidence: func_0AB9B8 fills the rectangles by layout id, func_0A5990 gives
 *   the rectangle width that is multiplied by value / 255, func_0A97F0 draws
 *   the coloured bar and func_12B448 supplies the text for each caption. What
 *   the two values stand for is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0BCF78; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0BCF78 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad00[0x18];
    int level;
    int health;
    char pad20[0x1C];
    int mode;
} Game;

extern char D_001E80D8[];
extern Game *D_001DDDAC;

extern void func_0B7710(void *p);
extern void func_0AC6B0(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern void func_0A5F50(unsigned int c);
extern int func_0AB9B8(unsigned int id, Rect *out, float v);
extern int func_0A5930(Rect *r);
extern int func_0A5990(Rect *r);
extern void func_0A7A40(short a, short b, char *text);
extern char *func_12B448(int key);
extern void func_0A5B10(Rect *r, short dx, short dy);
extern void func_0A97F0(float f0, float f1, short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f2);
extern void func_0A83A8(short a, short b, char *text, float d, float e);
extern void func_0A6E08(short a, short b, char *text, float d, float e);
extern void func_0A7CF8(short a, short b, char *text, float d, float e);

static __inline__ void DrawIcon(int id, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0AC6B0(id, 0, 0, 0, sx, sy, z, color, angle);
}

void func_0BCF78(void)
{
    Rect r;
    Rect t;
    int full;
    float fraction;

    func_0B7710(D_001E80D8);
    DrawIcon(0x3B6, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A5F50(0xFFFFFFFF);
    func_0AB9B8(0x19A, &r, 0.0f);
    func_0A7A40(func_0A5930(&r), r.bottom, func_12B448(0x1DC));
    DrawIcon(0x52B, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AB9B8(0x191, &r, 0.0f);
    func_0A5B10(&r, 1, 1);
    full = func_0A5990(&r);
    fraction = D_001DDDAC->health / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0A97F0(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0AB9B8(0x19F, &r, 0.0f);
    func_0A83A8(r.right, r.bottom, func_12B448(0x1CA), 0.75f, 0.75f);
    func_0AB9B8(0x1A2, &r, 0.0f);
    func_0A6E08(r.left, r.bottom, func_12B448(0x21B), 0.75f, 0.75f);
    func_0AB9B8(0x18F, &r, 0.0f);
    if (D_001DDDAC->mode == 4)
        r.left += 0x30;
    func_0AB9B8(0x1A2, &t, 0.0f);
    func_0A7CF8(func_0A5930(&r), t.bottom, func_12B448(0x302), 0.75f, 0.75f);
    func_0AB9B8(0x197, &r, 0.0f);
    func_0A5B10(&r, 1, 1);
    full = func_0A5990(&r);
    fraction = D_001DDDAC->level / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0A97F0(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
