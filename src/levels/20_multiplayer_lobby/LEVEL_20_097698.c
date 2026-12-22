/* RAC5 role
 * Symbol: func_097698
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_0010D230. A cell whose bit is not set by func_000318 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_0010D22C.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_0874F0. D_0010D224 selects one of four title text ids and the
 *   selected index is D_0010D228 + D_0010D23C + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x097698; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x097698 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_0010D220;
extern int D_0010D224;
extern int D_0010D228;
extern int D_0010D22C;
extern int D_0010D230;
extern int D_0010D23C;
extern float D_0010D240;
extern Rect D_0019A260;
extern Rect D_0019A250;

extern void func_085298(short x, short y, short w, short h, unsigned int c);
extern void func_081A58(unsigned int c);
extern int func_087440(int id, int f);
extern void func_087890(int a, unsigned int b, float c);
extern int func_0874F0(unsigned int id, Rect *out, float v);
extern int func_081408(Rect *r);
extern int func_081438(Rect *r);
extern void func_083578(short a, short b, char *text);
extern char *func_0E2118(int key);
extern void func_083EE0(short a, short b, char *text, float d, float e);
extern void func_082940(short a, short b, char *text, float d, float e);
extern void func_083830(short a, short b, char *text, float d, float e);
extern void func_081618(Rect *r, short dx, short dy);
extern int func_0816E0(float scale, Rect *r);
extern void func_085328(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_0881E8(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_096838(float a, float b);
extern void func_081E90(void);
extern void func_081F10(Rect *r);
extern void func_086338(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_000318(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_081E90();
    func_0881E8(id, 1, x, func_081438(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_081F10(clip);
}

void func_097698(void)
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
    func_085298(-16, -22, 0x200, 0x126, 0x4F100000);
    func_085298(-16, -18, 0x200, 0x122, 0x4F100000);
    func_085298(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_085298(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_081A58(0xFFFFFFFF);
    func_087440(0x51F, 0);
    func_087440(0x520, 0);
    func_087440(0x525, 0);
    func_087440(0x523, 0);
    func_087440(0x524, 0);
    func_087440(0x522, 0);
    func_087890(0x28, 0xFFFFFFFF, z);
    func_0874F0(0x17B, &r, z);
    func_083578(func_081408(&r), r.bottom, func_0E2118(0x1C1));
    func_0874F0(0x17C, &r, z);
    func_082940(r.left, r.bottom, func_0E2118(0x224), 1.0f, 1.0f);
    func_0874F0(0x17A, &r, 0.0f);
    func_083830(func_081408(&r), r.bottom, func_0E2118(0x318), 1.0f, 1.0f);
    func_0874F0(0x158, &r, 0.0f);
    func_083EE0(r.right, r.bottom, func_0E2118(0x1CA), 1.0f, 1.0f);
    func_087440(0x51F, 1);
    func_087440(0x520, 1);
    func_087440(0x525, 1);
    func_087440(0x523, 1);
    func_087440(0x524, 1);
    func_087440(0x522, 1);
    first = D_0010D224 * 7 + 349;
    func_0874F0(D_0010D228 + first, &D_0019A260, 0.0f);
    func_0881E8(0x51F, 1, func_081408(&D_0019A260), D_0010D220, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0881E8(0x520, 1, func_081408(&D_0019A250) - 9, D_0010D220, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0874F0(0x179, &r2, 0.0f);
    func_081F10(&r2);
    func_0881E8(0x525, 1, 0xBD - D_0010D230, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_0874F0(col + base, &r, 0.0f);
            r.left -= D_0010D230;
            r.right -= D_0010D230;
            if (func_000318(col, func_000270(row)) == 0) {
                func_086338(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_086338(id, &r, (id == 0x47) ? color : v);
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
    func_081E90();
    mode = 0;
    name = func_000190(D_0010D228 + D_0010D23C + 1);
    switch (D_0010D224) {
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
    func_0874F0(0x156, &r, 0.0f);
    func_083578(func_081408(&r), func_081438(&r), func_0E2118(mode));
    if (func_000318(D_0010D228 + D_0010D23C + 1, func_000270(D_0010D224))) {
        func_0874F0(0x157, &r, 0.0f);
        func_083578(func_081408(&r), func_081438(&r), func_0E2118(name));
    }
    func_0874F0(0x154, &r, 0.0f);
    box = r;
    func_085298(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_081618(&box, 2, 2);
    box.right = func_0816E0((float)D_0010D22C / 100.0f, &box);
    func_085328(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_0874F0(0x155, &r, 0.0f);
    sprintf(buf, func_0E2118(0x2B3), D_0010D22C);
    func_081A58(0xFF000000);
    func_082940(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_081A58(0xFFFFFFFF);
    func_082940(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_0881E8(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_096838(D_0010D240, 0.0f);
}
