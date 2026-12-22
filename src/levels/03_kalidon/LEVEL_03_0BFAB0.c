/* RAC5 role
 * Symbol: func_0BFAB0
 * Name: DrawStatusBars
 * Kind: descriptive
 * Subsystem: HUD / Menu
 * Confidence: high
 * Behavior: Draws a status panel: an opening text, two pieces of screen art,
 *   two bars whose filled width is a record value divided by 255, and four
 *   captions placed by named layout rectangles. Reads two integers and a mode
 *   from the record at D_0020C62C and returns nothing.
 * Evidence: func_0AE488 fills the rectangles by layout id, func_0A8460 gives
 *   the rectangle width that is multiplied by value / 255, func_0AC2C0 draws
 *   the coloured bar and func_130878 supplies the text for each caption. What
 *   the two values stand for is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BFAB0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BFAB0 */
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

extern char D_00216958[];
extern Game *D_0020C62C;

extern void func_0BA248(void *p);
extern void func_0AF180(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern void func_0A8A20(unsigned int c);
extern int func_0AE488(unsigned int id, Rect *out, float v);
extern int func_0A8400(Rect *r);
extern int func_0A8460(Rect *r);
extern void func_0AA510(short a, short b, char *text);
extern char *func_130878(int key);
extern void func_0A85E0(Rect *r, short dx, short dy);
extern void func_0AC2C0(float f0, float f1, short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f2);
extern void func_0AAE78(short a, short b, char *text, float d, float e);
extern void func_0A98D8(short a, short b, char *text, float d, float e);
extern void func_0AA7C8(short a, short b, char *text, float d, float e);

static __inline__ void DrawIcon(int id, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0AF180(id, 0, 0, 0, sx, sy, z, color, angle);
}

void func_0BFAB0(void)
{
    Rect r;
    Rect t;
    int full;
    float fraction;

    func_0BA248(D_00216958);
    DrawIcon(0x3B6, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A8A20(0xFFFFFFFF);
    func_0AE488(0x19A, &r, 0.0f);
    func_0AA510(func_0A8400(&r), r.bottom, func_130878(0x1DC));
    DrawIcon(0x52B, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AE488(0x191, &r, 0.0f);
    func_0A85E0(&r, 1, 1);
    full = func_0A8460(&r);
    fraction = D_0020C62C->health / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0AC2C0(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0AE488(0x19F, &r, 0.0f);
    func_0AAE78(r.right, r.bottom, func_130878(0x1CA), 0.75f, 0.75f);
    func_0AE488(0x1A2, &r, 0.0f);
    func_0A98D8(r.left, r.bottom, func_130878(0x21B), 0.75f, 0.75f);
    func_0AE488(0x18F, &r, 0.0f);
    if (D_0020C62C->mode == 4)
        r.left += 0x30;
    func_0AE488(0x1A2, &t, 0.0f);
    func_0AA7C8(func_0A8400(&r), t.bottom, func_130878(0x302), 0.75f, 0.75f);
    func_0AE488(0x197, &r, 0.0f);
    func_0A85E0(&r, 1, 1);
    full = func_0A8460(&r);
    fraction = D_0020C62C->level / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0AC2C0(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
