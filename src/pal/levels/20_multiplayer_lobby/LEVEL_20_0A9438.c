/* RAC5 role
 * Symbol: func_0A9438
 * Name: ConfirmSelectedItem
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Formats 0x1628 with the selected item's generated or localized name. Offers
 *   0x173C and 0x1649, then applies the action or cancels it.
 * Evidence: func_0B0680 selects the outcome. Only answer 1 calls func_0A9268, while
 *   answer 2 clears D_00114B38.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0AA120
 */
struct Obj0BEF08 {
    char pad0[0x14];
    int w14;
};

struct Ent0BEF08 {
    char pad0[0x10];
    int w10;
};

extern char D_0019E260[];
extern char D_0013BA10[];
extern char D_00113A38[];
extern int D_00114B38;

extern int sprintf(char *dst, const char *fmt, ...);
extern struct Obj0BEF08 *func_0B2020(char *p);
extern struct Ent0BEF08 *func_01EE10(int h, int n);
extern int func_01EDC8(int h, int n);
extern int func_0A90E8(struct Obj0BEF08 *o);
extern void func_01E578(char *a, char *buf, int h, int n, int m);
extern char *func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0B0680(void);
extern void func_0B0958(int a);
extern void func_0A9268(void);

void func_0A9438(void)
{
    char buf[256];
    struct Obj0BEF08 *o;
    struct Ent0BEF08 *e;
    unsigned int kind;
    int id;

    o = func_0B2020(D_0019E260);
    if (o != 0) {
        e = func_01EE10(o->w14, -1);
        if (e != 0) {
            if (func_0A90E8(o) != 0) {
                func_01E578(D_0013BA10, buf, o->w14, 3, 0xFF);
                sprintf(D_00113A38, func_0E2118(0x1628), buf);
            } else {
                id = e->w10;
                sprintf(D_00113A38, func_0E2118(0x1628), func_0E2118(id));
            }
        }
        func_0B0B78(3, D_00113A38, func_0E2118(0x173C), func_0E2118(0x1649));
    }
    kind = func_0B0680();
    func_01EDC8(o->w14, -1);
    func_01EE10(o->w14, -1);
    switch (kind) {
    case 1:
        func_0B0958(0);
        func_0A9268();
        break;
    case 2:
        func_0B0958(0);
        D_00114B38 = 0;
        break;
    case 0:
        break;
    }
}
