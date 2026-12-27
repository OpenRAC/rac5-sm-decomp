/* RAC5 role
 * Symbol: func_0A8420
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_0F1DC0 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_0F25E8. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A90F8
 */
extern unsigned char D_001558B0;
extern char *D_00155880;
extern int D_00155884;
extern int D_00155888;
extern char D_002435D0[];

struct Obj;
extern void func_0F4540(struct Obj *p);
extern int func_0F1DC0(void);
extern char *func_0F1378(int id);
extern int func_0F25E8(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0F4590(struct Obj *p, int v);

void func_0A8420(struct Obj *o)
{
    int ret;

    func_0F4540(o);
    ret = func_0F1DC0();
    D_001558B0 = ret;
    if (D_001558B0 != 0)
        sprintf(D_002435D0, func_0F1378(0x1AC6), func_0F25E8());
    else
        sprintf(D_002435D0, func_0F1378(0x1AC3), func_0F25E8());
    D_00155880 = D_002435D0;
    D_00155884 = (int)func_0F1378(0x173C);
    D_00155888 = (int)func_0F1378(0x1649);
    func_0F4590(o, 0x18);
}
