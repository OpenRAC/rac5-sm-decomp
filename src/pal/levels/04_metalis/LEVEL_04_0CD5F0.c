/* RAC5 role
 * Symbol: func_0CD5F0
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_13F378 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_13FBA0. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE378
 */
extern unsigned char D_0021A0F0;
extern char *D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern char D_00346590[];

struct Obj;
extern void func_141AF8(struct Obj *p);
extern int func_13F378(void);
extern char *func_13E930(int id);
extern int func_13FBA0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_141B48(struct Obj *p, int v);

void func_0CD5F0(struct Obj *o)
{
    int ret;

    func_141AF8(o);
    ret = func_13F378();
    D_0021A0F0 = ret;
    if (D_0021A0F0 != 0)
        sprintf(D_00346590, func_13E930(0x1AC6), func_13FBA0());
    else
        sprintf(D_00346590, func_13E930(0x1AC3), func_13FBA0());
    D_0021A0C0 = D_00346590;
    D_0021A0C4 = (int)func_13E930(0x173C);
    D_0021A0C8 = (int)func_13E930(0x1649);
    func_141B48(o, 0x18);
}
