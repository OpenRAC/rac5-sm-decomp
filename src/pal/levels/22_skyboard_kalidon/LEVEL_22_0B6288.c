/* RAC5 role
 * Symbol: func_0B6288
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_10A3C8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_10ABF0. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6FA0
 */
extern unsigned char D_0015FFB0;
extern char *D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern char D_00281950[];

struct Obj;
extern void func_10CB48(struct Obj *p);
extern int func_10A3C8(void);
extern char *func_109980(int id);
extern int func_10ABF0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_10CB98(struct Obj *p, int v);

void func_0B6288(struct Obj *o)
{
    int ret;

    func_10CB48(o);
    ret = func_10A3C8();
    D_0015FFB0 = ret;
    if (D_0015FFB0 != 0)
        sprintf(D_00281950, func_109980(0x1AC6), func_10ABF0());
    else
        sprintf(D_00281950, func_109980(0x1AC3), func_10ABF0());
    D_0015FF80 = D_00281950;
    D_0015FF84 = (int)func_109980(0x173C);
    D_0015FF88 = (int)func_109980(0x1649);
    func_10CB98(o, 0x18);
}
