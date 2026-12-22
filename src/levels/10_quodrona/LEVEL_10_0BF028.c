/* RAC5 role
 * Symbol: func_0BF028
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_00205AD0. A cell whose bit is not set by func_000318 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_00205ACC.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_0AF820. D_00205AC4 selects one of four title text ids and the
 *   selected index is D_00205AC8 + D_00205ADC + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0BF028; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0BF028 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_00205AC0;
extern int D_00205AC4;
extern int D_00205AC8;
extern int D_00205ACC;
extern int D_00205AD0;
extern int D_00205ADC;
extern float D_00205AE0;
extern Rect D_00331EE0;
extern Rect D_00331ED0;

extern void func_0AD5C8(short x, short y, short w, short h, unsigned int c);
extern void func_0A9DB8(unsigned int c);
extern int func_0AF770(int id, int f);
extern void func_0AFBC0(int a, unsigned int b, float c);
extern int func_0AF820(unsigned int id, Rect *out, float v);
extern int func_0A9798(Rect *r);
extern int func_0A97C8(Rect *r);
extern void func_0AB8A8(short a, short b, char *text);
extern char *func_130310(int key);
extern void func_0AC210(short a, short b, char *text, float d, float e);
extern void func_0AAC70(short a, short b, char *text, float d, float e);
extern void func_0ABB60(short a, short b, char *text, float d, float e);
extern void func_0A9978(Rect *r, short dx, short dy);
extern int func_0A9A40(float scale, Rect *r);
extern void func_0AD658(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_0B0518(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_0BE1C8(float a, float b);
extern void func_0AA1C0(void);
extern void func_0AA240(Rect *r);
extern void func_0AE668(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_000318(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_0AA1C0();
    func_0B0518(id, 1, x, func_0A97C8(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AA240(clip);
}

void func_0BF028(void)
{
    Rect r;
    Rect r2;
    Rect box;
    char buf[128];
    unsigned int color;
    unsigned int row;
    unsigned int col;
    int base;
    int a;
    int b;
    int sel;
    int id;
    int name;
    int mode;
    float z;
    int first;
    Rect *bnd;

    a = 0;
    b = 0;
    func_0AD5C8(-16, -22, 0x200, 0x126, 0x4F100000);
    func_0AD5C8(-16, -18, 0x200, 0x122, 0x4F100000);
    func_0AD5C8(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_0AD5C8(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_0A9DB8(0xFFFFFFFF);
    func_0AF770(0x51F, 0);
    func_0AF770(0x520, 0);
    func_0AF770(0x525, 0);
    func_0AF770(0x523, 0);
    func_0AF770(0x524, 0);
    func_0AF770(0x522, 0);
    func_0AFBC0(0x28, 0xFFFFFFFF, z);
    func_0AF820(0x17B, &r, z);
    func_0AB8A8(func_0A9798(&r), r.bottom, func_130310(0x1C1));
    func_0AF820(0x17C, &r, z);
    func_0AAC70(r.left, r.bottom, func_130310(0x224), 1.0f, 1.0f);
    func_0AF820(0x17A, &r, 0.0f);
    func_0ABB60(func_0A9798(&r), r.bottom, func_130310(0x318), 1.0f, 1.0f);
    func_0AF820(0x158, &r, 0.0f);
    func_0AC210(r.right, r.bottom, func_130310(0x1CA), 1.0f, 1.0f);
    func_0AF770(0x51F, 1);
    func_0AF770(0x520, 1);
    func_0AF770(0x525, 1);
    func_0AF770(0x523, 1);
    func_0AF770(0x524, 1);
    func_0AF770(0x522, 1);
    first = D_00205AC4 * 7 + 349;
    func_0AF820(D_00205AC8 + first, &D_00331EE0, 0.0f);
    func_0B0518(0x51F, 1, func_0A9798(&D_00331EE0), D_00205AC0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B0518(0x520, 1, func_0A9798(&D_00331ED0) - 9, D_00205AC0, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AF820(0x179, &r2, 0.0f);
    func_0AA240(&r2);
    func_0B0518(0x525, 1, 0xBD - D_00205AD0, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_0AF820(col + base, &r, 0.0f);
            r.left -= D_00205AD0;
            r.right -= D_00205AD0;
            if (func_000318(col, func_000270(row)) == 0) {
                func_0AE668(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_0AE668(id, &r, (id == 0x47) ? color : v);
                if (a == 0 && r.left < r2.left)
                    a = 1;
                else if (b == 0)
                    b = r.right > r2.right;
            }
            if (a)
                Arrow(0x523, 0x1B, &r, bnd);
            if (b)
                Arrow(0x524, 0x109, &r, bnd);
        }
    }
    func_0AA1C0();
    mode = 0;
    name = func_000190(D_00205AC8 + D_00205ADC + 1);
    switch (D_00205AC4) {
    case 0:
        mode = 0x225;
        break;
    case 1:
        mode = 0x226;
        break;
    case 2:
        mode = 0x227;
        break;
    case 3:
        mode = 0x228;
        break;
    }
    func_0AF820(0x156, &r, 0.0f);
    func_0AB8A8(func_0A9798(&r), func_0A97C8(&r), func_130310(mode));
    if (func_000318(D_00205AC8 + D_00205ADC + 1, func_000270(D_00205AC4))) {
        func_0AF820(0x157, &r, 0.0f);
        func_0AB8A8(func_0A9798(&r), func_0A97C8(&r), func_130310(name));
    }
    func_0AF820(0x154, &r, 0.0f);
    box = r;
    func_0AD5C8(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_0A9978(&box, 2, 2);
    box.right = func_0A9A40((float)D_00205ACC / 100.0f, &box);
    func_0AD658(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_0AF820(0x155, &r, 0.0f);
    sprintf(buf, func_130310(0x2B3), D_00205ACC);
    func_0A9DB8(0xFF000000);
    func_0AAC70(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_0A9DB8(0xFFFFFFFF);
    func_0AAC70(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_0B0518(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0BE1C8(D_00205AE0, 0.0f);
}
