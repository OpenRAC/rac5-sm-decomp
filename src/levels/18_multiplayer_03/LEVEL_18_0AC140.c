/* RAC5 role
 * Symbol: func_0AC140
 * Name: DrawSelectionGridMenu
 * Kind: descriptive
 * Subsystem: HUD / Menus
 * Confidence: medium
 * Behavior: Draws the backdrop, titles and cursor of a menu whose entries
 *   form four rows of seven cells. The cells are shifted sideways by the
 *   scroll offset D_001ABFD0. A cell whose bit is not set by func_000318 gets
 *   icon 0x47, the others get icon 5 or, for the entry chosen in that row, the
 *   icon from func_000140. Arrow icons are drawn when unlocked cells lie
 *   outside the clip rectangle. Below the grid it draws the row title, the
 *   selected entry's name when its bit is set, and a bar and number for the
 *   percentage D_001ABFCC.
 * Evidence: Cell rectangles come from table ids 348 + 7 * row + column
 *   through func_09BE08. D_001ABFC4 selects one of four title text ids and the
 *   selected index is D_001ABFC8 + D_001ABFDC + 1. The value is divided by 100
 *   to size the bar and is printed with a text format. What the entries stand
 *   for is not shown here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AC140; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AC140 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

extern int D_001ABFC0;
extern int D_001ABFC4;
extern int D_001ABFC8;
extern int D_001ABFCC;
extern int D_001ABFD0;
extern int D_001ABFDC;
extern float D_001ABFE0;
extern Rect D_00276DA0;
extern Rect D_00276D90;

extern void func_099BB0(short x, short y, short w, short h, unsigned int c);
extern void func_096370(unsigned int c);
extern int func_09BD58(int id, int f);
extern void func_09C1A8(int a, unsigned int b, float c);
extern int func_09BE08(unsigned int id, Rect *out, float v);
extern int func_095D20(Rect *r);
extern int func_095D50(Rect *r);
extern void func_097E90(short a, short b, char *text);
extern char *func_10DFE0(int key);
extern void func_0987F8(short a, short b, char *text, float d, float e);
extern void func_097258(short a, short b, char *text, float d, float e);
extern void func_098148(short a, short b, char *text, float d, float e);
extern void func_095F30(Rect *r, short dx, short dy);
extern int func_095FF8(float scale, Rect *r);
extern void func_099C40(short a, short b, short c, short d, unsigned int c0, unsigned int c1, unsigned int c2,
                        unsigned int c3, float f0, float f1, float f2);
extern void func_09CB00(int a, int b, int c, int d, float f0, float f1, float f2, unsigned int e, float f3);
extern void func_0AB2E0(float a, float b);
extern void func_0967A8(void);
extern void func_096828(Rect *r);
extern void func_09AC50(int icon, Rect *r, unsigned int color);
extern int func_000270(int value);
extern unsigned int func_0002D8(int index);
extern unsigned int func_000318(int index, unsigned int bit);
extern int func_000140(int row, int column);
extern unsigned int func_000108(int index);
extern unsigned int func_000190(unsigned int index);
extern int sprintf(char *buf, const char *fmt, ...);

static __inline__ void Arrow(int id, int x, Rect *cell, Rect *clip)
{
    func_0967A8();
    func_09CB00(id, 1, x, func_095D50(cell), 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_096828(clip);
}

void func_0AC140(void)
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
    func_099BB0(-16, -22, 0x200, 0x126, 0x4F100000);
    func_099BB0(-16, -18, 0x200, 0x122, 0x4F100000);
    func_099BB0(-16, -14, 0x200, 0x11E, 0x4F100000);
    func_099BB0(-16, -10, 0x200, 0x11A, 0x4F100000);
    z = 0.0f;
    func_096370(0xFFFFFFFF);
    func_09BD58(0x51F, 0);
    func_09BD58(0x520, 0);
    func_09BD58(0x525, 0);
    func_09BD58(0x523, 0);
    func_09BD58(0x524, 0);
    func_09BD58(0x522, 0);
    func_09C1A8(0x28, 0xFFFFFFFF, z);
    func_09BE08(0x17B, &r, z);
    func_097E90(func_095D20(&r), r.bottom, func_10DFE0(0x1C1));
    func_09BE08(0x17C, &r, z);
    func_097258(r.left, r.bottom, func_10DFE0(0x224), 1.0f, 1.0f);
    func_09BE08(0x17A, &r, 0.0f);
    func_098148(func_095D20(&r), r.bottom, func_10DFE0(0x318), 1.0f, 1.0f);
    func_09BE08(0x158, &r, 0.0f);
    func_0987F8(r.right, r.bottom, func_10DFE0(0x1CA), 1.0f, 1.0f);
    func_09BD58(0x51F, 1);
    func_09BD58(0x520, 1);
    func_09BD58(0x525, 1);
    func_09BD58(0x523, 1);
    func_09BD58(0x524, 1);
    func_09BD58(0x522, 1);
    first = D_001ABFC4 * 7 + 349;
    func_09BE08(D_001ABFC8 + first, &D_00276DA0, 0.0f);
    func_09CB00(0x51F, 1, func_095D20(&D_00276DA0), D_001ABFC0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09CB00(0x520, 1, func_095D20(&D_00276D90) - 9, D_001ABFC0, 1.05f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09BE08(0x179, &r2, 0.0f);
    func_096828(&r2);
    func_09CB00(0x525, 1, 0xBD - D_001ABFD0, 0x8A, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    for (row = 0; row < 4; row++) {
        color = 0xFF808080;
        bnd = &r2;
        sel = func_0002D8(func_000270(row));
        base = row * 7 + 348;
        for (col = 1; col < 8; col++) {
            func_09BE08(col + base, &r, 0.0f);
            r.left -= D_001ABFD0;
            r.right -= D_001ABFD0;
            if (func_000318(col, func_000270(row)) == 0) {
                func_09AC50(0x47, &r, 0xFF808080);
            } else {
                int v;

                id = 5;
                if (sel == col)
                    id = func_000140(col, row);
                v = func_000108(col);
                func_09AC50(id, &r, (id == 0x47) ? color : v);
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
    func_0967A8();
    mode = 0;
    name = func_000190(D_001ABFC8 + D_001ABFDC + 1);
    switch (D_001ABFC4) {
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
    func_09BE08(0x156, &r, 0.0f);
    func_097E90(func_095D20(&r), func_095D50(&r), func_10DFE0(mode));
    if (func_000318(D_001ABFC8 + D_001ABFDC + 1, func_000270(D_001ABFC4))) {
        func_09BE08(0x157, &r, 0.0f);
        func_097E90(func_095D20(&r), func_095D50(&r), func_10DFE0(name));
    }
    func_09BE08(0x154, &r, 0.0f);
    box = r;
    func_099BB0(r.left, r.top, r.right, r.bottom, 0xFF000000);
    func_095F30(&box, 2, 2);
    box.right = func_095FF8((float)D_001ABFCC / 100.0f, &box);
    func_099C40(r.left, r.top, box.right, r.bottom, 0xFF09A5D0, 0xFF1C35FF, 0xFF09A5D0, 0xFF1C35FF, 1.0f, 1.0f, 0.0f);
    func_09BE08(0x155, &r, 0.0f);
    sprintf(buf, func_10DFE0(0x2B3), D_001ABFCC);
    func_096370(0xFF000000);
    func_097258(r.left + 1, r.bottom - 2, buf, 0.75f, 0.75f);
    func_096370(0xFFFFFFFF);
    func_097258(r.left, r.bottom - 3, buf, 0.75f, 0.75f);
    func_09CB00(0x522, 0, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0AB2E0(D_001ABFE0, 0.0f);
}
