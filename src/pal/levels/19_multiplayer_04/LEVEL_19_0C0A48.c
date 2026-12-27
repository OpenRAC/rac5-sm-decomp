/* RAC5 role
 * Symbol: func_0C0A48
 * Name: ConfirmModPurchase
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats text 0x1628 with the mod name and offers two choices only for a
 *   nonzero mod that passes the eligibility test. Accepting applies the change and
 *   cancelling clears the request.
 * Evidence: func_0C0748 supplies the mod ID and func_0222A0 checks it against the
 *   selected item. Answer one calls func_0C0988.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C17A0
 */
struct Obj0D1A78 {
    char pad0[0x24];
    int w24;
};

struct Ent0D1A78 {
    char pad0[8];
    int w8;
};

extern int D_0027AD18[];
extern char D_001B3628[];
extern int D_001B372C;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0C81F0(int *set);
extern char *func_021D50(unsigned int h, int n);
extern int func_0C0748(void);
extern struct Ent0D1A78 *func_022040(unsigned int id);
extern int func_0222A0(void *h, void *id, void *n);
extern char *func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0C5A28(void);
extern int func_021D08(int h, int n);
extern void func_0C5D00(int a);
extern void func_0C0988(void);

void func_0C0A48(void *arg)
{
    struct Obj0D1A78 *o;
    struct Ent0D1A78 *e;
    int id;
    int eid;
    unsigned int kind;

    (void)arg;
    o = (struct Obj0D1A78 *)func_0C81F0(D_0027AD18);
    if (o != 0) {
        func_021D50(o->w24, -1);
        id = func_0C0748();
        e = func_022040(id);
        if (e != 0) {
            eid = e->w8;
            sprintf(D_001B3628, func_10F9D0(0x1628), func_10F9D0(eid));
        }
        if (id != 0 && ((int (*)(int, int, int))func_0222A0)(o->w24, id, -1) == 0) {
            func_0C5F20(3, D_001B3628, func_10F9D0(0x173C), func_10F9D0(0x1649));
        } else {
            D_001B372C = 0;
        }
    }
    kind = func_0C5A28();
    func_021D08(o->w24, -1);
    func_021D50(o->w24, -1);
    switch (kind) {
    case 1:
        func_0C5D00(0);
        func_0C0988();
        break;
    case 2:
        func_0C5D00(0);
        D_001B372C = 0;
        break;
    case 0:
        break;
    }
}
