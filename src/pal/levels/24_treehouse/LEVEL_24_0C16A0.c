/* RAC5 role
 * Symbol: func_0C16A0
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_1289F8 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_129220. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C23C8
 */
extern unsigned char D_001D18B0;
extern char *D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern char D_002F7C50[];

struct Obj;
extern void func_12B178(struct Obj *p);
extern int func_1289F8(void);
extern char *func_127FB0(int id);
extern int func_129220(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_12B1C8(struct Obj *p, int v);

void func_0C16A0(struct Obj *o)
{
    int ret;

    func_12B178(o);
    ret = func_1289F8();
    D_001D18B0 = ret;
    if (D_001D18B0 != 0)
        sprintf(D_002F7C50, func_127FB0(0x1AC6), func_129220());
    else
        sprintf(D_002F7C50, func_127FB0(0x1AC3), func_129220());
    D_001D1880 = D_002F7C50;
    D_001D1884 = (int)func_127FB0(0x173C);
    D_001D1888 = (int)func_127FB0(0x1649);
    func_12B1C8(o, 0x18);
}
