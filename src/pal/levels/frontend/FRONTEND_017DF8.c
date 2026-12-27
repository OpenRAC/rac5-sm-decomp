/* RAC5 role
 * Symbol: func_017DF8
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_0208C8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_0210B0. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018F70
 */
extern unsigned char D_000304B0;
extern char *D_00030480;
extern int D_00030484;
extern int D_00030488;
extern char D_001973B8[];

struct Obj;
extern void func_022938(struct Obj *p);
extern int func_0208C8(void);
extern char *func_01F778(int id);
extern int func_0210B0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_022988(struct Obj *p, int v);

void func_017DF8(struct Obj *o)
{
    int ret;

    func_022938(o);
    ret = func_0208C8();
    D_000304B0 = ret;
    if (D_000304B0 != 0)
        sprintf(D_001973B8, func_01F778(0x1AC6), func_0210B0());
    else
        sprintf(D_001973B8, func_01F778(0x1AC3), func_0210B0());
    D_00030480 = D_001973B8;
    D_00030484 = (int)func_01F778(0x173C);
    D_00030488 = (int)func_01F778(0x1649);
    func_022988(o, 0x18);
}
