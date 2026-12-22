/* RAC5 role
 * Symbol: func_0B75A0
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_001CD750. A cell whose bit is not set by func_000390 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_001CD74C.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_0A7F80. D_001CD744 selects one of four title text ids and the
 *   selected index is D_001CD748 + D_001CD75C + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B75A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B75A0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_001CD740;
extern int D_001CD744;
extern int D_001CD748;
extern int D_001CD74C;
extern int D_001CD750;
extern int D_001CD75C;
extern float D_001CD760;
extern Rect D_002F49A0;
extern Rect D_002F4990;

extern void func_0A5D28(short x, short y, short w, short h, unsigned int c);
extern void func_0A2518(unsigned int c);
extern int func_0A7ED0(int id, int f);
extern void func_0A8320(int a, unsigned int b, float c);
extern int func_0A7F80(unsigned int id, Rect *out, float v);
extern int func_0A1EF8(Rect *r);
extern int func_0A1F28(Rect *r);
extern void func_0A4008(short a, short b, char *text);
extern char *func_127FB0(int key);
extern void func_0A4970(short a, short b, char *text, float d, float e);
extern void func_0A33D0(short a, short b, char *text, float d, float e);
extern void func_0A42C0(short a, short b, char *text, float d, float e);
extern void func_0A20D8(Rect *r, short dx, short dy);
extern int func_0A21A0(float scale, Rect *r);
extern void func_0A5DB8(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_0A8C78(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_0B6740(float a, float b);
extern void func_0A2920(void);
extern void func_0A29A0(Rect *r);
extern void func_0A6DC8(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_000390(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_0A2920();
    func_0A8C78(id, 1, x, func_0A1F28(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A29A0(clip);
}

void func_0B75A0(void)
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
    func_0A5D28(-16, -22, 0x200, 0x126, 0x4F100000);
    func_0A5D28(-16, -18, 0x200, 0x122, 0x4F100000);
    func_0A5D28(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_0A5D28(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_0A2518(0xFFFFFFFF);
    func_0A7ED0(0x51F, 0);
    func_0A7ED0(0x520, 0);
    func_0A7ED0(0x525, 0);
    func_0A7ED0(0x523, 0);
    func_0A7ED0(0x524, 0);
    func_0A7ED0(0x522, 0);
    func_0A8320(0x28, 0xFFFFFFFF, z);
    func_0A7F80(0x17B, &r, z);
    func_0A4008(func_0A1EF8(&r), r.bottom, func_127FB0(0x1C1));
    func_0A7F80(0x17C, &r, z);
    func_0A33D0(r.left, r.bottom, func_127FB0(0x224), 1.0f, 1.0f);
    func_0A7F80(0x17A, &r, 0.0f);
    func_0A42C0(func_0A1EF8(&r), r.bottom, func_127FB0(0x318), 1.0f, 1.0f);
    func_0A7F80(0x158, &r, 0.0f);
    func_0A4970(r.right, r.bottom, func_127FB0(0x1CA), 1.0f, 1.0f);
    func_0A7ED0(0x51F, 1);
    func_0A7ED0(0x520, 1);
    func_0A7ED0(0x525, 1);
    func_0A7ED0(0x523, 1);
    func_0A7ED0(0x524, 1);
    func_0A7ED0(0x522, 1);
    first = D_001CD744 * 7 + 349;
    func_0A7F80(D_001CD748 + first, &D_002F49A0, 0.0f);
    func_0A8C78(0x51F, 1, func_0A1EF8(&D_002F49A0), D_001CD740, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A8C78(0x520, 1, func_0A1EF8(&D_002F4990) - 9, D_001CD740, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x179, &r2, 0.0f);
    func_0A29A0(&r2);
    func_0A8C78(0x525, 1, 0xBD - D_001CD750, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_0A7F80(col + base, &r, 0.0f);
            r.left -= D_001CD750;
            r.right -= D_001CD750;
            if (func_000390(col, func_000270(row)) == 0) {
                func_0A6DC8(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_0A6DC8(id, &r, (id == 0x47) ? color : v);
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
    func_0A2920();
    mode = 0;
    name = func_000190(D_001CD748 + D_001CD75C + 1);
    switch (D_001CD744) {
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
    func_0A7F80(0x156, &r, 0.0f);
    func_0A4008(func_0A1EF8(&r), func_0A1F28(&r), func_127FB0(mode));
    if (func_000390(D_001CD748 + D_001CD75C + 1, func_000270(D_001CD744))) {
        func_0A7F80(0x157, &r, 0.0f);
        func_0A4008(func_0A1EF8(&r), func_0A1F28(&r), func_127FB0(name));
    }
    func_0A7F80(0x154, &r, 0.0f);
    box = r;
    func_0A5D28(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_0A20D8(&box, 2, 2);
    box.right = func_0A21A0((float)D_001CD74C / 100.0f, &box);
    func_0A5DB8(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_0A7F80(0x155, &r, 0.0f);
    sprintf(buf, func_127FB0(0x2B3), D_001CD74C);
    func_0A2518(0xFF000000);
    func_0A33D0(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_0A2518(0xFFFFFFFF);
    func_0A33D0(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_0A8C78(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B6740(D_001CD760, 0.0f);
}
