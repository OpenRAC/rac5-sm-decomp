/* RAC5 role
 * Symbol: func_0CFAF8
 * Name: DrawPauseEntryDetails
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Draws heading 0x167E, the list and footer 0x15FB. Updates the selected
 *   description and shows up to two markers and a second label for that entry.
 * Evidence: The entry table D_00378860 controls both func_145690 calls and supplies the
 *   key for func_143480.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D0858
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

extern char D_00378760[];
extern Entry *D_00378860[];
extern int D_0025CE00[];
extern Panel D_00378808;
extern Obj *D_002499CC;

extern void func_0B93E0(float f, int a, unsigned int b);
extern int func_0B9040(int id, short *buf, float f);
extern int func_0B2F78(short *buf);
extern int func_1439E8(int id);
extern int func_143480(int a, int b);
extern void func_0B50C8(int x, int y, int text);
extern void func_0B57D8(int x, int y, int text);
extern Obj *func_0C52F8(char *p);
extern void func_0C5350(char *p);
extern void func_145690(int slot, short *buf, unsigned int c);
extern void func_0B5E00(Panel *p);
extern void func_0B5E38(Panel *p);

void func_0CFAF8(void)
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

    func_0B93E0(0.0f, 0x38, 0xFFFFFFFF);
    func_0B9040(0x218, buf, 0.0f);
    x = func_0B2F78(buf);
    y = buf[6];
    func_0B50C8(x, y, func_1439E8(0x167E));
    o = func_0C52F8(D_00378760);
    if (o != 0) {
        e = D_00378860[o->idx_d4];
        if (D_0025CE00[e->a_30] != 0) {
            func_0B9040(0x213, buf, 0.0f);
            func_145690(0, buf, 0xFFFFFFFF);
        }
        if (e->b_34 != 0) {
            func_0B9040(0x217, buf, 0.0f);
            func_145690(1, buf, 0xFFFFFFFF);
        }
        D_00378808.w_14 = func_1439E8(o->id_d0);
        if (D_002499CC != o) {
            func_0B5E00(&D_00378808);
            D_002499CC = o;
        }
        func_0B5E38(&D_00378808);
    }
    func_0C5350(D_00378760);
    func_0B9040(0x20E, buf, 0.0f);
    x2 = buf[4];
    y2 = buf[6];
    func_0B57D8(x2, y2, func_1439E8(0x15FB));
    if (o != 0) {
        func_0B9040(0x214, buf2, 0.0f);
        text = func_143480(D_00378860[o->idx_d4]->a_30, 0);
        func_0B57D8(buf2[4], buf2[2], text);
    }
}
