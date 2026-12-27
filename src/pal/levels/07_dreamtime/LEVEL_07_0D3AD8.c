/* RAC5 role
 * Symbol: func_0D3AD8
 * Name: ConfirmModPurchase
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats text 0x1628 with the mod name and offers two choices only for a
 *   nonzero mod that passes the eligibility test. Accepting applies the change and
 *   cancelling clears the request.
 * Evidence: func_0D37D8 supplies the mod ID and func_025260 checks it against the
 *   selected item. Answer one calls func_0D3A18.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D48C0
 */
struct Obj0D1A78 {
    char pad0[0x24];
    int w24;
};

struct Ent0D1A78 {
    char pad0[8];
    int w8;
};

extern int D_00342418[];
extern char D_002188F8[];
extern int D_002189FC;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0DB280(int *set);
extern char *func_024C38(unsigned int h, int n);
extern int func_0D37D8(void);
extern struct Ent0D1A78 *func_025000(unsigned int id);
extern int func_025260(void *h, void *id, void *n);
extern char *func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0D8AB8(void);
extern int func_024BF0(int h, int n);
extern void func_0D8D90(int a);
extern void func_0D3A18(void);

void func_0D3AD8(void *arg)
{
    struct Obj0D1A78 *o;
    struct Ent0D1A78 *e;
    int id;
    int eid;
    unsigned int kind;

    (void)arg;
    o = (struct Obj0D1A78 *)func_0DB280(D_00342418);
    if (o != 0) {
        func_024C38(o->w24, -1);
        id = func_0D37D8();
        e = func_025000(id);
        if (e != 0) {
            eid = e->w8;
            sprintf(D_002188F8, func_1354B0(0x1628), func_1354B0(eid));
        }
        if (id != 0 && ((int (*)(int, int, int))func_025260)(o->w24, id, -1) == 0) {
            func_0D8FB0(3, D_002188F8, func_1354B0(0x173C), func_1354B0(0x1649));
        } else {
            D_002189FC = 0;
        }
    }
    kind = func_0D8AB8();
    func_024BF0(o->w24, -1);
    func_024C38(o->w24, -1);
    switch (kind) {
    case 1:
        func_0D8D90(0);
        func_0D3A18();
        break;
    case 2:
        func_0D8D90(0);
        D_002189FC = 0;
        break;
    case 0:
        break;
    }
}
