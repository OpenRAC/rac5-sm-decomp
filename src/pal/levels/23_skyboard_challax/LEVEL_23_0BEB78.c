/* RAC5 role
 * Symbol: func_0BEB78
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_124670 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_124E98. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF890
 */
extern unsigned char D_001D4030;
extern char *D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern char D_002FD1D0[];

struct Obj;
extern void func_126DF0(struct Obj *p);
extern int func_124670(void);
extern char *func_123C28(int id);
extern int func_124E98(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_126E40(struct Obj *p, int v);

void func_0BEB78(struct Obj *o)
{
    int ret;

    func_126DF0(o);
    ret = func_124670();
    D_001D4030 = ret;
    if (D_001D4030 != 0)
        sprintf(D_002FD1D0, func_123C28(0x1AC6), func_124E98());
    else
        sprintf(D_002FD1D0, func_123C28(0x1AC3), func_124E98());
    D_001D4000 = D_002FD1D0;
    D_001D4004 = (int)func_123C28(0x173C);
    D_001D4008 = (int)func_123C28(0x1649);
    func_126E40(o, 0x18);
}
