/* RAC5 role
 * Symbol: func_0C7DD8
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_132EF8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_133720. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8B60
 */
extern unsigned char D_00200C30;
extern char *D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern char D_0032BD90[];

struct Obj;
extern void func_135678(struct Obj *p);
extern int func_132EF8(void);
extern char *func_1324B0(int id);
extern int func_133720(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_1356C8(struct Obj *p, int v);

void func_0C7DD8(struct Obj *o)
{
    int ret;

    func_135678(o);
    ret = func_132EF8();
    D_00200C30 = ret;
    if (D_00200C30 != 0)
        sprintf(D_0032BD90, func_1324B0(0x1AC6), func_133720());
    else
        sprintf(D_0032BD90, func_1324B0(0x1AC3), func_133720());
    D_00200C00 = D_0032BD90;
    D_00200C04 = (int)func_1324B0(0x173C);
    D_00200C08 = (int)func_1324B0(0x1649);
    func_1356C8(o, 0x18);
}
