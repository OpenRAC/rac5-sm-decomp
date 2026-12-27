/* RAC5 role
 * Symbol: func_0CCC00
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_0021A0D0 skips the card check in func_0CCA40.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CD988
 */
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern char D_0021A0D0;

struct Obj {
    char pad00[0x10];
};

extern void func_141AF8(struct Obj *p);
extern int func_13E930(int id);
extern void func_141B48(struct Obj *p, int v);

void func_0CCC00(struct Obj *o)
{
    func_141AF8(o);
    D_0021A0C0 = func_13E930(0x1ACA);
    D_0021A0C4 = func_13E930(0x173B);
    D_0021A0C8 = func_13E930(0x164A);
    D_0021A0D0 = 0;
    func_141B48(o, 0x18);
}
