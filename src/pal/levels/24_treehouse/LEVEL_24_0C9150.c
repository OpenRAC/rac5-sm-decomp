/* RAC5 role
 * Symbol: func_0C9150
 * Name: ConfirmVendorSelection
 * Kind: descriptive
 * Subsystem: Frontend / Shop
 * Confidence: high
 * Behavior: Formats prompt 0x1628 with the selected item's generated or localized name.
 *   Answer one applies the action and answer two clears the pending request.
 * Evidence: func_021B80 builds the alternate name. func_0C8F80 handles acceptance and
 *   D_001D5228 tracks the pending dialog.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C9ED8
 */
struct Obj0CF810 {
    char pad0[0x14];
    int w14;
};

struct Ent0CF810 {
    char pad0[0x10];
    int w10;
};

extern int D_002F8860[];
extern char D_00201040[];
extern char D_001D4128[];
extern int D_001D5228;

extern int sprintf(char *dst, const char *fmt, ...);
extern int func_0D1D60(int *set);
extern struct Ent0CF810 *func_022448(int h, int n);
extern int func_022400(int h, int n);
extern int func_0C8E00(struct Obj0CF810 *o);
extern void func_021B80(char *a, char *buf, int h, int n, int m);
extern char *func_127FB0(int id);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern unsigned int func_0D03B0(void);
extern void func_0D0688(int a);
extern void func_0C8F80(void);

void func_0C9150(void)
{
    char buf[256];
    struct Obj0CF810 *o;
    struct Ent0CF810 *e;
    unsigned int kind;
    int id;

    o = (struct Obj0CF810 *)func_0D1D60(D_002F8860);
    if (o != 0) {
        e = func_022448(o->w14, -1);
        if (e != 0) {
            if (func_0C8E00(o) != 0) {
                func_021B80(D_00201040, buf, o->w14, 4, 0xFF);
                sprintf(D_001D4128, func_127FB0(0x1628), buf);
            } else {
                id = e->w10;
                sprintf(D_001D4128, func_127FB0(0x1628), func_127FB0(id));
            }
        }
        func_0D08A8(3, D_001D4128, func_127FB0(0x173C), func_127FB0(0x1649));
    }
    kind = func_0D03B0();
    func_022400(o->w14, -1);
    func_022448(o->w14, -1);
    switch (kind) {
    case 1:
        func_0D0688(0);
        func_0C8F80();
        break;
    case 2:
        func_0D0688(0);
        D_001D5228 = 0;
        break;
    case 0:
        break;
    }
}
