/* RAC5 role
 * Symbol: func_0C5F48
 * Name: DrawPauseEntryDetails
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws heading 0x167E, the list and footer 0x15FB. Updates the selected
 *   description and shows up to two markers and a second label for that entry.
 * Evidence: The entry table D_003329E0 controls both func_131FD8 calls and supplies the
 *   key for func_12FDA8.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C6CA8
 */
typedef struct Obj {
    char pad_00[0xD0];
    int id_d0;
    int idx_d4;
} Obj;

typedef struct Entry {
    char pad_00[0x30];
    int a_30;
    int b_34;
} Entry;

typedef struct Panel {
    char pad_00[0x14];
    int w_14;
} Panel;

extern char D_003328E0[];
extern Entry *D_003329E0[];
extern int D_0021C100[];
extern Panel D_00332988;
extern Obj *D_00209B0C;

extern void func_0AFBC0(float f, int a, unsigned int b);
extern int func_0AF820(int id, short *buf, float f);
extern int func_0A9798(short *buf);
extern int func_130310(int id);
extern int func_12FDA8(int a, int b);
extern void func_0AB8A8(int x, int y, int text);
extern void func_0ABFB8(int x, int y, int text);
extern Obj *func_0BB750(char *p);
extern void func_0BB7A8(char *p);
extern void func_131FD8(int slot, short *buf, unsigned int c);
extern void func_0AC5E0(Panel *p);
extern void func_0AC618(Panel *p);

void func_0C5F48(void)
{
    short buf[8];
    short buf2[8];
    short x;
    short y;
    short x2;
    short y2;
    Obj *o;
    Entry *e;
    int text;

    func_0AFBC0(0.0f, 0x38, 0xFFFFFFFF);
    func_0AF820(0x218, buf, 0.0f);
    x = func_0A9798(buf);
    y = buf[6];
    func_0AB8A8(x, y, func_130310(0x167E));
    o = func_0BB750(D_003328E0);
    if (o != 0) {
        e = D_003329E0[o->idx_d4];
        if (D_0021C100[e->a_30] != 0) {
            func_0AF820(0x213, buf, 0.0f);
            func_131FD8(0, buf, 0xFFFFFFFF);
        }
        if (e->b_34 != 0) {
            func_0AF820(0x217, buf, 0.0f);
            func_131FD8(1, buf, 0xFFFFFFFF);
        }
        D_00332988.w_14 = func_130310(o->id_d0);
        if (D_00209B0C != o) {
            func_0AC5E0(&D_00332988);
            D_00209B0C = o;
        }
        func_0AC618(&D_00332988);
    }
    func_0BB7A8(D_003328E0);
    func_0AF820(0x20E, buf, 0.0f);
    x2 = buf[4];
    y2 = buf[6];
    func_0ABFB8(x2, y2, func_130310(0x15FB));
    if (o != 0) {
        func_0AF820(0x214, buf2, 0.0f);
        text = func_12FDA8(D_003329E0[o->idx_d4]->a_30, 0);
        func_0ABFB8(buf2[4], buf2[2], text);
    }
}
