/* RAC5 role
 * Symbol: func_0D2D00
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_144430 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_144C58. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3A88
 */
extern unsigned char D_00249AF0;
extern char *D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern char D_0037B010[];

struct Obj;
extern void func_146BB0(struct Obj *p);
extern int func_144430(void);
extern char *func_1439E8(int id);
extern int func_144C58(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_146C00(struct Obj *p, int v);

void func_0D2D00(struct Obj *o)
{
    int ret;

    func_146BB0(o);
    ret = func_144430();
    D_00249AF0 = ret;
    if (D_00249AF0 != 0)
        sprintf(D_0037B010, func_1439E8(0x1AC6), func_144C58());
    else
        sprintf(D_0037B010, func_1439E8(0x1AC3), func_144C58());
    D_00249AC0 = D_0037B010;
    D_00249AC4 = (int)func_1439E8(0x173C);
    D_00249AC8 = (int)func_1439E8(0x1649);
    func_146C00(o, 0x18);
}
