/* RAC5 role
 * Symbol: func_0CABF0
 * Name: DrawStatusBars
 * Kind: descriptive
 * Subsystem: HUD / Menu
 * Confidence: high
 * Behavior: Draws a status panel: an opening text, two pieces of screen art,
 *   two bars whose filled width is a record value divided by 255, and four
 *   captions placed by named layout rectangles. Reads two integers and a mode
 *   from the record at D_0023CB2C and returns nothing.
 * Evidence: func_0B9040 fills the rectangles by layout id, func_0B2FD8 gives
 *   the rectangle width that is multiplied by value / 255, func_0B6E78 draws
 *   the coloured bar and func_1439E8 supplies the text for each caption. What
 *   the two values stand for is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CABF0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CABF0 */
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

extern char D_00247198[];
extern Game *D_0023CB2C;

extern void func_0C5350(void *p);
extern void func_0B9D38(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern void func_0B35D8(unsigned int c);
extern int func_0B9040(unsigned int id, Rect *out, float v);
extern int func_0B2F78(Rect *r);
extern int func_0B2FD8(Rect *r);
extern void func_0B50C8(short a, short b, char *text);
extern char *func_1439E8(int key);
extern void func_0B3158(Rect *r, short dx, short dy);
extern void func_0B6E78(float f0, float f1, short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f2);
extern void func_0B5A30(short a, short b, char *text, float d, float e);
extern void func_0B4490(short a, short b, char *text, float d, float e);
extern void func_0B5380(short a, short b, char *text, float d, float e);

static __inline__ void DrawIcon(int id, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0B9D38(id, 0, 0, 0, sx, sy, z, color, angle);
}

void func_0CABF0(void)
{
    Rect r;
    Rect t;
    int full;
    float fraction;

    func_0C5350(D_00247198);
    DrawIcon(0x3B6, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0B35D8(0xFFFFFFFF);
    func_0B9040(0x19A, &r, 0.0f);
    func_0B50C8(func_0B2F78(&r), r.bottom, func_1439E8(0x1DC));
    DrawIcon(0x52B, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0B9040(0x191, &r, 0.0f);
    func_0B3158(&r, 1, 1);
    full = func_0B2FD8(&r);
    fraction = D_0023CB2C->health / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0B6E78(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0B9040(0x19F, &r, 0.0f);
    func_0B5A30(r.right, r.bottom, func_1439E8(0x1CA), 0.75f, 0.75f);
    func_0B9040(0x1A2, &r, 0.0f);
    func_0B4490(r.left, r.bottom, func_1439E8(0x21B), 0.75f, 0.75f);
    func_0B9040(0x18F, &r, 0.0f);
    if (D_0023CB2C->mode == 4)
        r.left += 0x30;
    func_0B9040(0x1A2, &t, 0.0f);
    func_0B5380(func_0B2F78(&r), t.bottom, func_1439E8(0x302), 0.75f, 0.75f);
    func_0B9040(0x197, &r, 0.0f);
    func_0B3158(&r, 1, 1);
    full = func_0B2FD8(&r);
    fraction = D_0023CB2C->level / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0B6E78(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
