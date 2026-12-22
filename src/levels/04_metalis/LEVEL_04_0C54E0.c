/* RAC5 role
 * Symbol: func_0C54E0
 * Name: DrawStatusBars
 * Kind: descriptive
 * Subsystem: HUD / Menu
 * Confidence: high
 * Behavior: Draws a status panel: an opening text, two pieces of screen art,
 *   two bars whose filled width is a record value divided by 255, and four
 *   captions placed by named layout rectangles. Reads two integers and a mode
 *   from the record at D_0020D12C and returns nothing.
 * Evidence: func_0B3958 fills the rectangles by layout id, func_0AD8F0 gives
 *   the rectangle width that is multiplied by value / 255, func_0B1790 draws
 *   the coloured bar and func_13E930 supplies the text for each caption. What
 *   the two values stand for is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C54E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C54E0 */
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

extern char D_00217798[];
extern Game *D_0020D12C;

extern void func_0BFC40(void *p);
extern void func_0B4650(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern void func_0ADEF0(unsigned int c);
extern int func_0B3958(unsigned int id, Rect *out, float v);
extern int func_0AD890(Rect *r);
extern int func_0AD8F0(Rect *r);
extern void func_0AF9E0(short a, short b, char *text);
extern char *func_13E930(int key);
extern void func_0ADA70(Rect *r, short dx, short dy);
extern void func_0B1790(float f0, float f1, short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f2);
extern void func_0B0348(short a, short b, char *text, float d, float e);
extern void func_0AEDA8(short a, short b, char *text, float d, float e);
extern void func_0AFC98(short a, short b, char *text, float d, float e);

static __inline__ void DrawIcon(int id, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B4650(id, 0, 0, 0, sx, sy, z, color, angle);
}

void func_0C54E0(void)
{
    Rect r;
    Rect t;
    int full;
    float fraction;

    func_0BFC40(D_00217798);
    DrawIcon(0x3B6, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0ADEF0(0xFFFFFFFF);
    func_0B3958(0x19A, &r, 0.0f);
    func_0AF9E0(func_0AD890(&r), r.bottom, func_13E930(0x1DC));
    DrawIcon(0x52B, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0B3958(0x191, &r, 0.0f);
    func_0ADA70(&r, 1, 1);
    full = func_0AD8F0(&r);
    fraction = D_0020D12C->health / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0B1790(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0B3958(0x19F, &r, 0.0f);
    func_0B0348(r.right, r.bottom, func_13E930(0x1CA), 0.75f, 0.75f);
    func_0B3958(0x1A2, &r, 0.0f);
    func_0AEDA8(r.left, r.bottom, func_13E930(0x21B), 0.75f, 0.75f);
    func_0B3958(0x18F, &r, 0.0f);
    if (D_0020D12C->mode == 4)
        r.left += 0x30;
    func_0B3958(0x1A2, &t, 0.0f);
    func_0AFC98(func_0AD890(&r), t.bottom, func_13E930(0x302), 0.75f, 0.75f);
    func_0B3958(0x197, &r, 0.0f);
    func_0ADA70(&r, 1, 1);
    full = func_0AD8F0(&r);
    fraction = D_0020D12C->level / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0B1790(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
