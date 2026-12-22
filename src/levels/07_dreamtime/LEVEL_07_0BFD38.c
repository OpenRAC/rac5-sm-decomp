/* RAC5 role
 * Symbol: func_0BFD38
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_00210DD0. A cell whose bit is not set by func_0004F8 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_00210DCC.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_0B0708. D_00210DC4 selects one of four title text ids and the
 *   selected index is D_00210DC8 + D_00210DDC + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0BFD38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0BFD38 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_00210DC0;
extern int D_00210DC4;
extern int D_00210DC8;
extern int D_00210DCC;
extern int D_00210DD0;
extern int D_00210DDC;
extern float D_00210DE0;
extern Rect D_0033E3E0;
extern Rect D_0033E3D0;

extern void func_0AE4B0(short x, short y, short w, short h, unsigned int c);
extern void func_0AACA0(unsigned int c);
extern int func_0B0658(int id, int f);
extern void func_0B0AA8(int a, unsigned int b, float c);
extern int func_0B0708(unsigned int id, Rect *out, float v);
extern int func_0AA680(Rect *r);
extern int func_0AA6B0(Rect *r);
extern void func_0AC790(short a, short b, char *text);
extern char *func_1354B0(int key);
extern void func_0AD0F8(short a, short b, char *text, float d, float e);
extern void func_0ABB58(short a, short b, char *text, float d, float e);
extern void func_0ACA48(short a, short b, char *text, float d, float e);
extern void func_0AA860(Rect *r, short dx, short dy);
extern int func_0AA928(float scale, Rect *r);
extern void func_0AE540(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_0B1400(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_0BEED8(float a, float b);
extern void func_0AB0A8(void);
extern void func_0AB128(Rect *r);
extern void func_0AF550(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_0004F8(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_0AB0A8();
    func_0B1400(id, 1, x, func_0AA6B0(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AB128(clip);
}

void func_0BFD38(void)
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
    func_0AE4B0(-16, -22, 0x200, 0x126, 0x4F100000);
    func_0AE4B0(-16, -18, 0x200, 0x122, 0x4F100000);
    func_0AE4B0(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_0AE4B0(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_0AACA0(0xFFFFFFFF);
    func_0B0658(0x51F, 0);
    func_0B0658(0x520, 0);
    func_0B0658(0x525, 0);
    func_0B0658(0x523, 0);
    func_0B0658(0x524, 0);
    func_0B0658(0x522, 0);
    func_0B0AA8(0x28, 0xFFFFFFFF, z);
    func_0B0708(0x17B, &r, z);
    func_0AC790(func_0AA680(&r), r.bottom, func_1354B0(0x1C1));
    func_0B0708(0x17C, &r, z);
    func_0ABB58(r.left, r.bottom, func_1354B0(0x224), 1.0f, 1.0f);
    func_0B0708(0x17A, &r, 0.0f);
    func_0ACA48(func_0AA680(&r), r.bottom, func_1354B0(0x318), 1.0f, 1.0f);
    func_0B0708(0x158, &r, 0.0f);
    func_0AD0F8(r.right, r.bottom, func_1354B0(0x1CA), 1.0f, 1.0f);
    func_0B0658(0x51F, 1);
    func_0B0658(0x520, 1);
    func_0B0658(0x525, 1);
    func_0B0658(0x523, 1);
    func_0B0658(0x524, 1);
    func_0B0658(0x522, 1);
    first = D_00210DC4 * 7 + 349;
    func_0B0708(D_00210DC8 + first, &D_0033E3E0, 0.0f);
    func_0B1400(0x51F, 1, func_0AA680(&D_0033E3E0), D_00210DC0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B1400(0x520, 1, func_0AA680(&D_0033E3D0) - 9, D_00210DC0, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B0708(0x179, &r2, 0.0f);
    func_0AB128(&r2);
    func_0B1400(0x525, 1, 0xBD - D_00210DD0, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_0B0708(col + base, &r, 0.0f);
            r.left -= D_00210DD0;
            r.right -= D_00210DD0;
            if (func_0004F8(col, func_000270(row)) == 0) {
                func_0AF550(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_0AF550(id, &r, (id == 0x47) ? color : v);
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
    func_0AB0A8();
    mode = 0;
    name = func_000190(D_00210DC8 + D_00210DDC + 1);
    switch (D_00210DC4) {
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
    func_0B0708(0x156, &r, 0.0f);
    func_0AC790(func_0AA680(&r), func_0AA6B0(&r), func_1354B0(mode));
    if (func_0004F8(D_00210DC8 + D_00210DDC + 1, func_000270(D_00210DC4))) {
        func_0B0708(0x157, &r, 0.0f);
        func_0AC790(func_0AA680(&r), func_0AA6B0(&r), func_1354B0(name));
    }
    func_0B0708(0x154, &r, 0.0f);
    box = r;
    func_0AE4B0(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_0AA860(&box, 2, 2);
    box.right = func_0AA928((float)D_00210DCC / 100.0f, &box);
    func_0AE540(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_0B0708(0x155, &r, 0.0f);
    sprintf(buf, func_1354B0(0x2B3), D_00210DCC);
    func_0AACA0(0xFF000000);
    func_0ABB58(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_0AACA0(0xFFFFFFFF);
    func_0ABB58(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_0B1400(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0BEED8(D_00210DE0, 0.0f);
}
