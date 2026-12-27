/* RAC5 role
 * Symbol: func_0C7BC0
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_1312C0 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_131AE8. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8948
 */
extern unsigned char D_002192B0;
extern char *D_00219280;
extern int D_00219284;
extern int D_00219288;
extern char D_00346C10[];

struct Obj;
extern void func_133A40(struct Obj *p);
extern int func_1312C0(void);
extern char *func_130878(int id);
extern int func_131AE8(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_133A90(struct Obj *p, int v);

void func_0C7BC0(struct Obj *o)
{
    int ret;

    func_133A40(o);
    ret = func_1312C0();
    D_002192B0 = ret;
    if (D_002192B0 != 0)
        sprintf(D_00346C10, func_130878(0x1AC6), func_131AE8());
    else
        sprintf(D_00346C10, func_130878(0x1AC3), func_131AE8());
    D_00219280 = D_00346C10;
    D_00219284 = (int)func_130878(0x173C);
    D_00219288 = (int)func_130878(0x1649);
    func_133A90(o, 0x18);
}
