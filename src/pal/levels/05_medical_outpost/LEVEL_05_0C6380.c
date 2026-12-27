/* RAC5 role
 * Symbol: func_0C6380
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_12E870 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_12F098. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C70F8
 */
extern unsigned char D_001EFFB0;
extern char *D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern char D_00317C50[];

struct Obj;
extern void func_130FF0(struct Obj *p);
extern int func_12E870(void);
extern char *func_12DE28(int id);
extern int func_12F098(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_131040(struct Obj *p, int v);

void func_0C6380(struct Obj *o)
{
    int ret;

    func_130FF0(o);
    ret = func_12E870();
    D_001EFFB0 = ret;
    if (D_001EFFB0 != 0)
        sprintf(D_00317C50, func_12DE28(0x1AC6), func_12F098());
    else
        sprintf(D_00317C50, func_12DE28(0x1AC3), func_12F098());
    D_001EFF80 = D_00317C50;
    D_001EFF84 = (int)func_12DE28(0x173C);
    D_001EFF88 = (int)func_12DE28(0x1649);
    func_131040(o, 0x18);
}
