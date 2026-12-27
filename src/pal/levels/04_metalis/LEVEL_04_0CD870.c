/* RAC5 role
 * Symbol: func_0CD870
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_0021A0D0 makes
 *   func_0CCA40 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE5F8
 */
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern unsigned char D_0021A0D0;
typedef struct Obj Obj;
extern void func_141AF8(Obj *o);
extern int func_13E930(int value);
extern void func_141B48(Obj *o, int value);

void func_0CD870(Obj *o)
{
    func_141AF8(o);
    D_0021A0C0 = func_13E930(0x1A9E);
    D_0021A0C4 = func_13E930(0x173C);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 1;
    func_141B48(o, 0x18);
}
