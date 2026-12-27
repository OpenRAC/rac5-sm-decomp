/* RAC5 role
 * Symbol: func_0B6CC8
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001AEC88 makes
 *   func_0B5E98 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B79C0
 */
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned char D_001AEC88;
typedef struct Obj Obj;
extern void func_111D48(Obj *o);
extern int func_10F330(int value);
extern void func_111D98(Obj *o, int value);

void func_0B6CC8(Obj *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1A9E);
    D_001AEC7C = func_10F330(0x173C);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 1;
    func_111D98(o, 0x18);
}
