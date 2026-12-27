/* RAC5 role
 * Symbol: func_0BFFB8
 * Name: ConfirmModPurchase
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats text 0x1628 with the mod name and offers two choices only for a
 *   nonzero mod that passes the eligibility test. Accepting applies the change and
 *   cancelling clears the request.
 * Evidence: func_0BFCB8 supplies the mod ID and func_01FAD0 checks it against the
 *   selected item. Answer one calls func_0BFEF8.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C0D30
 */
struct Obj0D1A78 {
    char pad0[0x24];
    int w24;
};

struct Ent0D1A78 {
    char pad0[8];
    int w8;
};

extern int D_002826D8[];
extern char D_00163978[];
extern int D_00163A7C;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0C7760(int *set);
extern char *func_01F4A8(unsigned int h, int n);
extern int func_0BFCB8(void);
extern struct Ent0D1A78 *func_01F870(unsigned int id);
extern int func_01FAD0(void *h, void *id, void *n);
extern char *func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0C4F98(void);
extern int func_01F460(int h, int n);
extern void func_0C5270(int a);
extern void func_0BFEF8(void);

void func_0BFFB8(void *arg)
{
    struct Obj0D1A78 *o;
    struct Ent0D1A78 *e;
    int id;
    int eid;
    unsigned int kind;

    (void)arg;
    o = (struct Obj0D1A78 *)func_0C7760(D_002826D8);
    if (o != 0) {
        func_01F4A8(o->w24, -1);
        id = func_0BFCB8();
        e = func_01F870(id);
        if (e != 0) {
            eid = e->w8;
            sprintf(D_00163978, func_109980(0x1628), func_109980(eid));
        }
        if (id != 0 && ((int (*)(int, int, int))func_01FAD0)(o->w24, id, -1) == 0) {
            func_0C5490(3, D_00163978, func_109980(0x173C), func_109980(0x1649));
        } else {
            D_00163A7C = 0;
        }
    }
    kind = func_0C4F98();
    func_01F460(o->w24, -1);
    func_01F4A8(o->w24, -1);
    switch (kind) {
    case 1:
        func_0C5270(0);
        func_0BFEF8();
        break;
    case 2:
        func_0C5270(0);
        D_00163A7C = 0;
        break;
    case 0:
        break;
    }
}
