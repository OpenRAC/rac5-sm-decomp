/* RAC5 role
 * Symbol: func_0C88A8
 * Name: ConfirmModPurchase
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats text 0x1628 with the mod name and offers two choices only for a
 *   nonzero mod that passes the eligibility test. Accepting applies the change and
 *   cancelling clears the request.
 * Evidence: func_0C85A8 supplies the mod ID and func_022D38 checks it against the
 *   selected item. Answer one calls func_0C87E8.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C9620
 */
struct Obj0D1A78 {
    char pad0[0x24];
    int w24;
};

struct Ent0D1A78 {
    char pad0[8];
    int w8;
};

extern int D_002FDF58[];
extern char D_001D79F8[];
extern int D_001D7AFC;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0D0050(int *set);
extern char *func_022710(unsigned int h, int n);
extern int func_0C85A8(void);
extern struct Ent0D1A78 *func_022AD8(unsigned int id);
extern int func_022D38(void *h, void *id, void *n);
extern char *func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0CD888(void);
extern int func_0226C8(int h, int n);
extern void func_0CDB60(int a);
extern void func_0C87E8(void);

void func_0C88A8(void *arg)
{
    struct Obj0D1A78 *o;
    struct Ent0D1A78 *e;
    int id;
    int eid;
    unsigned int kind;

    (void)arg;
    o = (struct Obj0D1A78 *)func_0D0050(D_002FDF58);
    if (o != 0) {
        func_022710(o->w24, -1);
        id = func_0C85A8();
        e = func_022AD8(id);
        if (e != 0) {
            eid = e->w8;
            sprintf(D_001D79F8, func_123C28(0x1628), func_123C28(eid));
        }
        if (id != 0 && ((int (*)(int, int, int))func_022D38)(o->w24, id, -1) == 0) {
            func_0CDD80(3, D_001D79F8, func_123C28(0x173C), func_123C28(0x1649));
        } else {
            D_001D7AFC = 0;
        }
    }
    kind = func_0CD888();
    func_0226C8(o->w24, -1);
    func_022710(o->w24, -1);
    switch (kind) {
    case 1:
        func_0CDB60(0);
        func_0C87E8();
        break;
    case 2:
        func_0CDB60(0);
        D_001D7AFC = 0;
        break;
    case 0:
        break;
    }
}
