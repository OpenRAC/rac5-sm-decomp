/* RAC5 role
 * Symbol: func_0BE188
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001D4010 skips the card check in func_0BDFC8.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BEEA0
 */
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern char D_001D4010;

struct Obj {
    char pad00[0x10];
};

extern void func_126DF0(struct Obj *p);
extern int func_123C28(int id);
extern void func_126E40(struct Obj *p, int v);

void func_0BE188(struct Obj *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1ACA);
    D_001D4004 = func_123C28(0x173B);
    D_001D4008 = func_123C28(0x164A);
    D_001D4010 = 0;
    func_126E40(o, 0x18);
}
