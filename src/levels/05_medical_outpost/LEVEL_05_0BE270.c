/* RAC5 role
 * Symbol: func_0BE270
 * Name: DrawStatusBars
 * Kind: descriptive
 * Subsystem: HUD / Menu
 * Confidence: high
 * Behavior: Draws a status panel: an opening text, two pieces of screen art,
 *   two bars whose filled width is a record value divided by 255, and four
 *   captions placed by named layout rectangles. Reads two integers and a mode
 *   from the record at D_001E332C and returns nothing.
 * Evidence: func_0ACCC8 fills the rectangles by layout id, func_0A6CA0 gives
 *   the rectangle width that is multiplied by value / 255, func_0AAB00 draws
 *   the coloured bar and func_12DE28 supplies the text for each caption. What
 *   the two values stand for is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0BE270; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0BE270 */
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

extern char D_001ED658[];
extern Game *D_001E332C;

extern void func_0B8A08(void *p);
extern void func_0AD9C0(int id, int a, int b, int c, float f0, float f1, float f2, unsigned int color, float f3);
extern void func_0A7260(unsigned int c);
extern int func_0ACCC8(unsigned int id, Rect *out, float v);
extern int func_0A6C40(Rect *r);
extern int func_0A6CA0(Rect *r);
extern void func_0A8D50(short a, short b, char *text);
extern char *func_12DE28(int key);
extern void func_0A6E20(Rect *r, short dx, short dy);
extern void func_0AAB00(float f0, float f1, short left, short top, short right, short bottom,
                        unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float f2);
extern void func_0A96B8(short a, short b, char *text, float d, float e);
extern void func_0A8118(short a, short b, char *text, float d, float e);
extern void func_0A9008(short a, short b, char *text, float d, float e);

static __inline__ void DrawIcon(int id, unsigned int color, float sx, float sy, float z, float angle)
{
    func_0AD9C0(id, 0, 0, 0, sx, sy, z, color, angle);
}

void func_0BE270(void)
{
    Rect r;
    Rect t;
    int full;
    float fraction;

    func_0B8A08(D_001ED658);
    DrawIcon(0x3B6, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A7260(0xFFFFFFFF);
    func_0ACCC8(0x19A, &r, 0.0f);
    func_0A8D50(func_0A6C40(&r), r.bottom, func_12DE28(0x1DC));
    DrawIcon(0x52B, 0xFFFFFFFF, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0ACCC8(0x191, &r, 0.0f);
    func_0A6E20(&r, 1, 1);
    full = func_0A6CA0(&r);
    fraction = D_001E332C->health / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0AAB00(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
    func_0ACCC8(0x19F, &r, 0.0f);
    func_0A96B8(r.right, r.bottom, func_12DE28(0x1CA), 0.75f, 0.75f);
    func_0ACCC8(0x1A2, &r, 0.0f);
    func_0A8118(r.left, r.bottom, func_12DE28(0x21B), 0.75f, 0.75f);
    func_0ACCC8(0x18F, &r, 0.0f);
    if (D_001E332C->mode == 4)
        r.left += 0x30;
    func_0ACCC8(0x1A2, &t, 0.0f);
    func_0A9008(func_0A6C40(&r), t.bottom, func_12DE28(0x302), 0.75f, 0.75f);
    func_0ACCC8(0x197, &r, 0.0f);
    func_0A6E20(&r, 1, 1);
    full = func_0A6CA0(&r);
    fraction = D_001E332C->level / 255.0f;
    r.right = r.left + (short)(full * fraction) + 1;
    r.left += 1;
    func_0AAB00(1.0f, 1.0f, r.left, r.top, r.right, r.bottom, 0xFF00FF40, 0xFFB0FFE0, 0xFF00FF40, 0xFFB0FFE0, 0.0f);
}
