/* RAC5 role
 * Symbol: func_0CCAC0
 * Name: ConfirmVendorSelection
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats prompt 0x1628 with the selected item's generated or localized name.
 *   Answer one applies the action and answer two clears the pending request.
 * Evidence: func_022F98 builds the alternate name. func_0CC8F0 handles acceptance and
 *   D_001EE3A8 tracks the pending dialog.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0CD8A8
 */
struct Obj0CF810 {
    char pad0[0x14];
    int w14;
};

struct Ent0CF810 {
    char pad0[0x10];
    int w10;
};

extern int D_00314120[];
extern char D_0021C8C0[];
extern char D_001ED2A8[];
extern int D_001EE3A8;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0D56A8(int *set);
extern struct Ent0CF810 *func_023968(int h, int n);
extern int func_023920(int h, int n);
extern int func_0CC770(struct Obj0CF810 *o);
extern void func_022F98(char *a, char *buf, int h, int n, int m);
extern char *func_12B448(int id);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0D3D08(void);
extern void func_0D3FE0(int a);
extern void func_0CC8F0(void);

void func_0CCAC0(void)
{
    char buf[256];
    struct Obj0CF810 *o;
    struct Ent0CF810 *e;
    unsigned int kind;
    int id;

    o = (struct Obj0CF810 *)func_0D56A8(D_00314120);
    if (o != 0) {
        e = func_023968(o->w14, -1);
        if (e != 0) {
            if (func_0CC770(o) != 0) {
                func_022F98(D_0021C8C0, buf, o->w14, 4, 0xFF);
                sprintf(D_001ED2A8, func_12B448(0x1628), buf);
            } else {
                id = e->w10;
                sprintf(D_001ED2A8, func_12B448(0x1628), func_12B448(id));
            }
        }
        func_0D4200(3, D_001ED2A8, func_12B448(0x173C), func_12B448(0x1649));
    }
    kind = func_0D3D08();
    func_023920(o->w14, -1);
    func_023968(o->w14, -1);
    switch (kind) {
    case 1:
        func_0D3FE0(0);
        func_0CC8F0();
        break;
    case 2:
        func_0D3FE0(0);
        D_001EE3A8 = 0;
        break;
    case 0:
        break;
    }
}
