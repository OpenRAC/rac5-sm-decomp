/* RAC5 role
 * Symbol: func_0C9E38
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_135EF8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_136720. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CABC0
 */
extern unsigned char D_00214F30;
extern char *D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern char D_00341690[];

struct Obj;
extern void func_138678(struct Obj *p);
extern int func_135EF8(void);
extern char *func_1354B0(int id);
extern int func_136720(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_1386C8(struct Obj *p, int v);

void func_0C9E38(struct Obj *o)
{
    int ret;

    func_138678(o);
    ret = func_135EF8();
    D_00214F30 = ret;
    if (D_00214F30 != 0)
        sprintf(D_00341690, func_1354B0(0x1AC6), func_136720());
    else
        sprintf(D_00341690, func_1354B0(0x1AC3), func_136720());
    D_00214F00 = D_00341690;
    D_00214F04 = (int)func_1354B0(0x173C);
    D_00214F08 = (int)func_1354B0(0x1649);
    func_1386C8(o, 0x18);
}
