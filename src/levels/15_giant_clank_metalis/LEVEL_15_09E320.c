/* RAC5 role
 * Symbol: func_09E320
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_00151750. A cell whose bit is not set by func_000390 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_0015174C.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_08EFD0. D_00151744 selects one of four title text ids and the
 *   selected index is D_00151748 + D_0015175C + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x09E320; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x09E320 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_00151740;
extern int D_00151744;
extern int D_00151748;
extern int D_0015174C;
extern int D_00151750;
extern int D_0015175C;
extern float D_00151760;
extern Rect D_00240320;
extern Rect D_00240310;

extern void func_08CD78(short x, short y, short w, short h, unsigned int c);
extern void func_089568(unsigned int c);
extern int func_08EF20(int id, int f);
extern void func_08F370(int a, unsigned int b, float c);
extern int func_08EFD0(unsigned int id, Rect *out, float v);
extern int func_088F48(Rect *r);
extern int func_088F78(Rect *r);
extern void func_08B058(short a, short b, char *text);
extern char *func_0F1378(int key);
extern void func_08B9C0(short a, short b, char *text, float d, float e);
extern void func_08A420(short a, short b, char *text, float d, float e);
extern void func_08B310(short a, short b, char *text, float d, float e);
extern void func_089128(Rect *r, short dx, short dy);
extern int func_0891F0(float scale, Rect *r);
extern void func_08CE08(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_08FCC8(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_09D4C0(float a, float b);
extern void func_089970(void);
extern void func_0899F0(Rect *r);
extern void func_08DE18(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_000390(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_089970();
    func_08FCC8(id, 1, x, func_088F78(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0899F0(clip);
}

void func_09E320(void)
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
    func_08CD78(-16, -22, 0x200, 0x126, 0x4F100000);
    func_08CD78(-16, -18, 0x200, 0x122, 0x4F100000);
    func_08CD78(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_08CD78(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_089568(0xFFFFFFFF);
    func_08EF20(0x51F, 0);
    func_08EF20(0x520, 0);
    func_08EF20(0x525, 0);
    func_08EF20(0x523, 0);
    func_08EF20(0x524, 0);
    func_08EF20(0x522, 0);
    func_08F370(0x28, 0xFFFFFFFF, z);
    func_08EFD0(0x17B, &r, z);
    func_08B058(func_088F48(&r), r.bottom, func_0F1378(0x1C1));
    func_08EFD0(0x17C, &r, z);
    func_08A420(r.left, r.bottom, func_0F1378(0x224), 1.0f, 1.0f);
    func_08EFD0(0x17A, &r, 0.0f);
    func_08B310(func_088F48(&r), r.bottom, func_0F1378(0x318), 1.0f, 1.0f);
    func_08EFD0(0x158, &r, 0.0f);
    func_08B9C0(r.right, r.bottom, func_0F1378(0x1CA), 1.0f, 1.0f);
    func_08EF20(0x51F, 1);
    func_08EF20(0x520, 1);
    func_08EF20(0x525, 1);
    func_08EF20(0x523, 1);
    func_08EF20(0x524, 1);
    func_08EF20(0x522, 1);
    first = D_00151744 * 7 + 349;
    func_08EFD0(D_00151748 + first, &D_00240320, 0.0f);
    func_08FCC8(0x51F, 1, func_088F48(&D_00240320), D_00151740, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_08FCC8(0x520, 1, func_088F48(&D_00240310) - 9, D_00151740, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_08EFD0(0x179, &r2, 0.0f);
    func_0899F0(&r2);
    func_08FCC8(0x525, 1, 0xBD - D_00151750, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_08EFD0(col + base, &r, 0.0f);
            r.left -= D_00151750;
            r.right -= D_00151750;
            if (func_000390(col, func_000270(row)) == 0) {
                func_08DE18(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_08DE18(id, &r, (id == 0x47) ? color : v);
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
    func_089970();
    mode = 0;
    name = func_000190(D_00151748 + D_0015175C + 1);
    switch (D_00151744) {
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
    func_08EFD0(0x156, &r, 0.0f);
    func_08B058(func_088F48(&r), func_088F78(&r), func_0F1378(mode));
    if (func_000390(D_00151748 + D_0015175C + 1, func_000270(D_00151744))) {
        func_08EFD0(0x157, &r, 0.0f);
        func_08B058(func_088F48(&r), func_088F78(&r), func_0F1378(name));
    }
    func_08EFD0(0x154, &r, 0.0f);
    box = r;
    func_08CD78(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_089128(&box, 2, 2);
    box.right = func_0891F0((float)D_0015174C / 100.0f, &box);
    func_08CE08(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_08EFD0(0x155, &r, 0.0f);
    sprintf(buf, func_0F1378(0x2B3), D_0015174C);
    func_089568(0xFF000000);
    func_08A420(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_089568(0xFFFFFFFF);
    func_08A420(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_08FCC8(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09D4C0(D_00151760, 0.0f);
}
