/* RAC5 role
 * Symbol: func_0C26D8
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_1295C8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_129DF0. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3450
 */
extern unsigned char D_001EFB30;
extern char *D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern char D_00318B10[];

struct Obj;
extern void func_12BD48(struct Obj *p);
extern int func_1295C8(void);
extern char *func_128B80(int id);
extern int func_129DF0(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_12BD98(struct Obj *p, int v);

void func_0C26D8(struct Obj *o)
{
    int ret;

    func_12BD48(o);
    ret = func_1295C8();
    D_001EFB30 = ret;
    if (D_001EFB30 != 0)
        sprintf(D_00318B10, func_128B80(0x1AC6), func_129DF0());
    else
        sprintf(D_00318B10, func_128B80(0x1AC3), func_129DF0());
    D_001EFB00 = D_00318B10;
    D_001EFB04 = (int)func_128B80(0x173C);
    D_001EFB08 = (int)func_128B80(0x1649);
    func_12BD98(o, 0x18);
}
