/* RAC5 role
 * Symbol: func_0B5A20
 * Name: PromptContinueWithoutSaving
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to continue without a save or show the missing card warning with
 *   the required space in KB.
 * Evidence: func_10E9A0 selects 0x1AC6 or 0x1AC3. Only the latter uses the size from
 *   func_10F138. State 24 offers OK and Cancel.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6718
 */
extern unsigned char D_001B0128;
extern char *D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern char D_0027A050[];

struct Obj;
extern void func_1109F8(struct Obj *p);
extern int func_10E9A0(void);
extern char *func_10DFE0(int id);
extern int func_10F138(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_110A48(struct Obj *p, int v);

void func_0B5A20(struct Obj *o)
{
    int ret;

    func_1109F8(o);
    ret = func_10E9A0();
    D_001B0128 = ret;
    if (D_001B0128 != 0)
        sprintf(D_0027A050, func_10DFE0(0x1AC6), func_10F138());
    else
        sprintf(D_0027A050, func_10DFE0(0x1AC3), func_10F138());
    D_001B00F8 = D_0027A050;
    D_001B00FC = (int)func_10DFE0(0x173C);
    D_001B0100 = (int)func_10DFE0(0x1649);
    func_110A48(o, 0x18);
}
