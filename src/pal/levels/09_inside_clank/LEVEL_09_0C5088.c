/* RAC5 role
 * Symbol: func_0C5088
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_12BE90 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_12C6B8. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5E10
 */
extern unsigned char D_001EAA30;
extern char *D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern char D_00313510[];

struct Obj;
extern void func_12E610(struct Obj *p);
extern int func_12BE90(void);
extern char *func_12B448(int id);
extern int func_12C6B8(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_12E660(struct Obj *p, int v);

void func_0C5088(struct Obj *o)
{
    int ret;

    func_12E610(o);
    ret = func_12BE90();
    D_001EAA30 = ret;
    if (D_001EAA30 != 0)
        sprintf(D_00313510, func_12B448(0x1AC6), func_12C6B8());
    else
        sprintf(D_00313510, func_12B448(0x1AC3), func_12C6B8());
    D_001EAA00 = D_00313510;
    D_001EAA04 = (int)func_12B448(0x173C);
    D_001EAA08 = (int)func_12B448(0x1649);
    func_12E660(o, 0x18);
}
