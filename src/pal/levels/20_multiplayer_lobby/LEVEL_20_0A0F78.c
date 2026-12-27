/* RAC5 role
 * Symbol: func_0A0F78
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_0E2AD8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_0E3270. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1C00
 */
extern unsigned char D_00111388;
extern char *D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern char D_0019D510[];

struct Obj;
extern void func_0E4B30(struct Obj *p);
extern int func_0E2AD8(void);
extern char *func_0E2118(int id);
extern int func_0E3270(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0E4B80(struct Obj *p, int v);

void func_0A0F78(struct Obj *o)
{
    int ret;

    func_0E4B30(o);
    ret = func_0E2AD8();
    D_00111388 = ret;
    if (D_00111388 != 0)
        sprintf(D_0019D510, func_0E2118(0x1AC6), func_0E3270());
    else
        sprintf(D_0019D510, func_0E2118(0x1AC3), func_0E3270());
    D_00111358 = D_0019D510;
    D_0011135C = (int)func_0E2118(0x173C);
    D_00111360 = (int)func_0E2118(0x1649);
    func_0E4B80(o, 0x18);
}
