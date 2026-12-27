/* RAC5 role
 * Symbol: func_0B6320
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_110390 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_110B28. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7018
 */
extern unsigned char D_001AFE28;
extern char *D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern char D_00279E50[];

struct Obj;
extern void func_1123E8(struct Obj *p);
extern int func_110390(void);
extern char *func_10F9D0(int id);
extern int func_110B28(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_112438(struct Obj *p, int v);

void func_0B6320(struct Obj *o)
{
    int ret;

    func_1123E8(o);
    ret = func_110390();
    D_001AFE28 = ret;
    if (D_001AFE28 != 0)
        sprintf(D_00279E50, func_10F9D0(0x1AC6), func_110B28());
    else
        sprintf(D_00279E50, func_10F9D0(0x1AC3), func_110B28());
    D_001AFDF8 = D_00279E50;
    D_001AFDFC = (int)func_10F9D0(0x173C);
    D_001AFE00 = (int)func_10F9D0(0x1649);
    func_112438(o, 0x18);
}
