/* RAC5 role
 * Symbol: func_0C9218
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_130D58 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_1315A0. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9FA0
 */
extern unsigned char D_00209C30;
extern char *D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern char D_00335190[];

struct Obj;
extern void func_1334F8(struct Obj *p);
extern int func_130D58(void);
extern char *func_130310(int id);
extern int func_1315A0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_133548(struct Obj *p, int v);

void func_0C9218(struct Obj *o)
{
    int ret;

    func_1334F8(o);
    ret = func_130D58();
    D_00209C30 = ret;
    if (D_00209C30 != 0)
        sprintf(D_00335190, func_130310(0x1AC6), func_1315A0());
    else
        sprintf(D_00335190, func_130310(0x1AC3), func_1315A0());
    D_00209C00 = D_00335190;
    D_00209C04 = (int)func_130310(0x173C);
    D_00209C08 = (int)func_130310(0x1649);
    func_133548(o, 0x18);
}
