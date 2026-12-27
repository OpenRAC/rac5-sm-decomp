/* RAC5 role
 * Symbol: func_0C06B0
 * Name: ConfirmModPurchase
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats text 0x1628 with the mod name and offers two choices only for a
 *   nonzero mod that passes the eligibility test. Accepting applies the change and
 *   cancelling clears the request.
 * Evidence: func_0C03B0 supplies the mod ID and func_021FE0 checks it against the
 *   selected item. Answer one calls func_0C05F0.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C1408
 */
struct Obj0D1A78 {
    char pad0[0x24];
    int w24;
};

struct Ent0D1A78 {
    char pad0[8];
    int w8;
};

extern int D_0026BE98[];
extern char D_001A5AA8[];
extern int D_001A5BAC;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0C7E58(int *set);
extern char *func_021A90(unsigned int h, int n);
extern int func_0C03B0(void);
extern struct Ent0D1A78 *func_021D80(unsigned int id);
extern int func_021FE0(void *h, void *id, void *n);
extern char *func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0C5690(void);
extern int func_021A48(int h, int n);
extern void func_0C5968(int a);
extern void func_0C05F0(void);

void func_0C06B0(void *arg)
{
    struct Obj0D1A78 *o;
    struct Ent0D1A78 *e;
    int id;
    int eid;
    unsigned int kind;

    (void)arg;
    o = (struct Obj0D1A78 *)func_0C7E58(D_0026BE98);
    if (o != 0) {
        func_021A90(o->w24, -1);
        id = func_0C03B0();
        e = func_021D80(id);
        if (e != 0) {
            eid = e->w8;
            sprintf(D_001A5AA8, func_10E8A8(0x1628), func_10E8A8(eid));
        }
        if (id != 0 && ((int (*)(int, int, int))func_021FE0)(o->w24, id, -1) == 0) {
            func_0C5B88(3, D_001A5AA8, func_10E8A8(0x173C), func_10E8A8(0x1649));
        } else {
            D_001A5BAC = 0;
        }
    }
    kind = func_0C5690();
    func_021A48(o->w24, -1);
    func_021A90(o->w24, -1);
    switch (kind) {
    case 1:
        func_0C5968(0);
        func_0C05F0();
        break;
    case 2:
        func_0C5968(0);
        D_001A5BAC = 0;
        break;
    case 0:
        break;
    }
}
