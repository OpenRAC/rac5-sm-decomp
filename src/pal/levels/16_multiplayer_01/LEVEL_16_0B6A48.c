/* RAC5 role
 * Symbol: func_0B6A48
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_10FCF0 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_110488. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7740
 */
extern unsigned char D_001AECA8;
extern char *D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern char D_00279CD0[];

struct Obj;
extern void func_111D48(struct Obj *p);
extern int func_10FCF0(void);
extern char *func_10F330(int id);
extern int func_110488(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_111D98(struct Obj *p, int v);

void func_0B6A48(struct Obj *o)
{
    int ret;

    func_111D48(o);
    ret = func_10FCF0();
    D_001AECA8 = ret;
    if (D_001AECA8 != 0)
        sprintf(D_00279CD0, func_10F330(0x1AC6), func_110488());
    else
        sprintf(D_00279CD0, func_10F330(0x1AC3), func_110488());
    D_001AEC78 = D_00279CD0;
    D_001AEC7C = (int)func_10F330(0x173C);
    D_001AEC80 = (int)func_10F330(0x1649);
    func_111D98(o, 0x18);
}
