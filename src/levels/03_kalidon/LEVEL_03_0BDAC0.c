/* RAC5 role
 * Symbol: func_0BDAC0
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_00215150. A cell whose bit is not set by func_0004F8 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_0021514C.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_0AE488. D_00215144 selects one of four title text ids and the
 *   selected index is D_00215148 + D_0021515C + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0BDAC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0BDAC0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_00215140;
extern int D_00215144;
extern int D_00215148;
extern int D_0021514C;
extern int D_00215150;
extern int D_0021515C;
extern float D_00215160;
extern Rect D_00343960;
extern Rect D_00343950;

extern void func_0AC230(short x, short y, short w, short h, unsigned int c);
extern void func_0A8A20(unsigned int c);
extern int func_0AE3D8(int id, int f);
extern void func_0AE828(int a, unsigned int b, float c);
extern int func_0AE488(unsigned int id, Rect *out, float v);
extern int func_0A8400(Rect *r);
extern int func_0A8430(Rect *r);
extern void func_0AA510(short a, short b, char *text);
extern char *func_130878(int key);
extern void func_0AAE78(short a, short b, char *text, float d, float e);
extern void func_0A98D8(short a, short b, char *text, float d, float e);
extern void func_0AA7C8(short a, short b, char *text, float d, float e);
extern void func_0A85E0(Rect *r, short dx, short dy);
extern int func_0A86A8(float scale, Rect *r);
extern void func_0AC2C0(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_0AF180(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_0BCC60(float a, float b);
extern void func_0A8E28(void);
extern void func_0A8EA8(Rect *r);
extern void func_0AD2D0(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_0004F8(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_0A8E28();
    func_0AF180(id, 1, x, func_0A8430(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A8EA8(clip);
}

void func_0BDAC0(void)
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
    func_0AC230(-16, -22, 0x200, 0x126, 0x4F100000);
    func_0AC230(-16, -18, 0x200, 0x122, 0x4F100000);
    func_0AC230(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_0AC230(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_0A8A20(0xFFFFFFFF);
    func_0AE3D8(0x51F, 0);
    func_0AE3D8(0x520, 0);
    func_0AE3D8(0x525, 0);
    func_0AE3D8(0x523, 0);
    func_0AE3D8(0x524, 0);
    func_0AE3D8(0x522, 0);
    func_0AE828(0x28, 0xFFFFFFFF, z);
    func_0AE488(0x17B, &r, z);
    func_0AA510(func_0A8400(&r), r.bottom, func_130878(0x1C1));
    func_0AE488(0x17C, &r, z);
    func_0A98D8(r.left, r.bottom, func_130878(0x224), 1.0f, 1.0f);
    func_0AE488(0x17A, &r, 0.0f);
    func_0AA7C8(func_0A8400(&r), r.bottom, func_130878(0x318), 1.0f, 1.0f);
    func_0AE488(0x158, &r, 0.0f);
    func_0AAE78(r.right, r.bottom, func_130878(0x1CA), 1.0f, 1.0f);
    func_0AE3D8(0x51F, 1);
    func_0AE3D8(0x520, 1);
    func_0AE3D8(0x525, 1);
    func_0AE3D8(0x523, 1);
    func_0AE3D8(0x524, 1);
    func_0AE3D8(0x522, 1);
    first = D_00215144 * 7 + 349;
    func_0AE488(D_00215148 + first, &D_00343960, 0.0f);
    func_0AF180(0x51F, 1, func_0A8400(&D_00343960), D_00215140, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AF180(0x520, 1, func_0A8400(&D_00343950) - 9, D_00215140, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AE488(0x179, &r2, 0.0f);
    func_0A8EA8(&r2);
    func_0AF180(0x525, 1, 0xBD - D_00215150, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_0AE488(col + base, &r, 0.0f);
            r.left -= D_00215150;
            r.right -= D_00215150;
            if (func_0004F8(col, func_000270(row)) == 0) {
                func_0AD2D0(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_0AD2D0(id, &r, (id == 0x47) ? color : v);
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
    func_0A8E28();
    mode = 0;
    name = func_000190(D_00215148 + D_0021515C + 1);
    switch (D_00215144) {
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
    func_0AE488(0x156, &r, 0.0f);
    func_0AA510(func_0A8400(&r), func_0A8430(&r), func_130878(mode));
    if (func_0004F8(D_00215148 + D_0021515C + 1, func_000270(D_00215144))) {
        func_0AE488(0x157, &r, 0.0f);
        func_0AA510(func_0A8400(&r), func_0A8430(&r), func_130878(name));
    }
    func_0AE488(0x154, &r, 0.0f);
    box = r;
    func_0AC230(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_0A85E0(&box, 2, 2);
    box.right = func_0A86A8((float)D_0021514C / 100.0f, &box);
    func_0AC2C0(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_0AE488(0x155, &r, 0.0f);
    sprintf(buf, func_130878(0x2B3), D_0021514C);
    func_0A8A20(0xFF000000);
    func_0A98D8(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_0A8A20(0xFFFFFFFF);
    func_0A98D8(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_0AF180(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0BCC60(D_00215160, 0.0f);
}
