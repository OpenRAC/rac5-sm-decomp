/* RAC5 role
 * Symbol: func_0B6208
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001A2288 makes
 *   func_0B53D8 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6F00
 */
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned char D_001A2288;
typedef struct Obj Obj;
extern void func_1112C0(Obj *o);
extern int func_10E8A8(int value);
extern void func_111310(Obj *o, int value);

void func_0B6208(Obj *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1A9E);
    D_001A227C = func_10E8A8(0x173C);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 1;
    func_111310(o, 0x18);
}
