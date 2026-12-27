/* RAC5 role
 * Symbol: func_0B5F88
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_10F268 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_10FA00. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6C80
 */
extern unsigned char D_001A22A8;
extern char *D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern char D_0026AFD0[];

struct Obj;
extern void func_1112C0(struct Obj *p);
extern int func_10F268(void);
extern char *func_10E8A8(int id);
extern int func_10FA00(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_111310(struct Obj *p, int v);

void func_0B5F88(struct Obj *o)
{
    int ret;

    func_1112C0(o);
    ret = func_10F268();
    D_001A22A8 = ret;
    if (D_001A22A8 != 0)
        sprintf(D_0026AFD0, func_10E8A8(0x1AC6), func_10FA00());
    else
        sprintf(D_0026AFD0, func_10E8A8(0x1AC3), func_10FA00());
    D_001A2278 = D_0026AFD0;
    D_001A227C = (int)func_10E8A8(0x173C);
    D_001A2280 = (int)func_10E8A8(0x1649);
    func_111310(o, 0x18);
}
