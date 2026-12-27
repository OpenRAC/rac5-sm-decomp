/* RAC5 role
 * Symbol: func_0CE6E8
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_1392A8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_139AD0. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF470
 */
extern unsigned char D_00215BF0;
extern char *D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern char D_00343290[];

struct Obj;
extern void func_13BA28(struct Obj *p);
extern int func_1392A8(void);
extern char *func_138860(int id);
extern int func_139AD0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_13BA78(struct Obj *p, int v);

void func_0CE6E8(struct Obj *o)
{
    int ret;

    func_13BA28(o);
    ret = func_1392A8();
    D_00215BF0 = ret;
    if (D_00215BF0 != 0)
        sprintf(D_00343290, func_138860(0x1AC6), func_139AD0());
    else
        sprintf(D_00343290, func_138860(0x1AC3), func_139AD0());
    D_00215BC0 = D_00343290;
    D_00215BC4 = (int)func_138860(0x173C);
    D_00215BC8 = (int)func_138860(0x1649);
    func_13BA78(o, 0x18);
}
