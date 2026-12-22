/* RAC5 role
 * Symbol: func_0A0310
 * Name: DrawStatusBars
 * Kind: descriptive
 * Subsystem: HUD / Menu
 * Confidence: high
 * Behavior: Draws a status panel: an opening text, two pieces of screen art,
 *   two bars whose filled width is a record value divided by 255, and four
 *   captions placed by named layout rectangles. Reads two integers and a mode
 *   from the record at D_00148C2C and returns nothing.
 * Evidence: func_08EFD0 fills the rectangles by layout id, func_088FA8 gives
 *   the rectangle width that is multiplied by value / 255, func_08CE08 draws
 *   the coloured bar and func_0F1378 supplies the text for each caption. What
 *   the two values stand for is not established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A0310; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A0310 */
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

extern char D_00152F58[];
extern Game *D_00148C2C;

extern void func_09AAA8(void *p);
extern void func_08FCC8(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern void func_089568(unsigned int c);
extern int func_08EFD0(unsigned int id, Rect *out, float v);
extern int func_088F48(Rect *r);
extern int func_088FA8(Rect *r);
extern void func_08B058(short a, short b, char *text);
extern char *func_0F1378(int key);
extern void func_089128(Rect *r, short dx, short dy);
extern void func_08CE08(float f0, float f1, short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f2);
extern void func_08B9C0(short a, short b, char *text, float d, float e);
extern void func_08A420(short a, short b, char *text, float d, float e);
extern void func_08B310(short a, short b, char *text, float d, float e);

static __inline__ void DrawIcon(int id, unsigned int color, float sx, float sy, float z, float angle)
{
    func_08FCC8(id, 0, 0, 0, sx, sy, z, color, angle);
}

void func_0A0310(void)
{
    Rect r;
    Rect t;
    int full;
    float fraction;

    func_09AAA8(D_00152F58);
    DrawIcon(0x3B6, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x19A, &r, 0.0f);
    func_08B058(func_088F48(&r), r.bottom, func_0F1378(0x1DC));
    DrawIcon(0x52B, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_08EFD0(0x191, &r, 0.0f);
    func_089128(&r, 1, 1);
    full = func_088FA8(&r);
    fraction = D_00148C2C->health / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_08CE08(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_08EFD0(0x19F, &r, 0.0f);
    func_08B9C0(r.right, r.bottom, func_0F1378(0x1CA), 0.75f, 0.75f);
    func_08EFD0(0x1A2, &r, 0.0f);
    func_08A420(r.left, r.bottom, func_0F1378(0x21B), 0.75f, 0.75f);
    func_08EFD0(0x18F, &r, 0.0f);
    if (D_00148C2C->mode == 4)
        r.left += 0x30;
    func_08EFD0(0x1A2, &t, 0.0f);
    func_08B310(func_088F48(&r), t.bottom, func_0F1378(0x302), 0.75f, 0.75f);
    func_08EFD0(0x197, &r, 0.0f);
    func_089128(&r, 1, 1);
    full = func_088FA8(&r);
    fraction = D_00148C2C->level / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_08CE08(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
