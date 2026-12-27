/* RAC5 role
 * Symbol: func_0B5898
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_0015FF90 skips the card check in func_0B56D8.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B65B0
 */
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern char D_0015FF90;

struct Obj {
    char pad00[0x10];
};

extern void func_10CB48(struct Obj *p);
extern int func_109980(int id);
extern void func_10CB98(struct Obj *p, int v);

void func_0B5898(struct Obj *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1ACA);
    D_0015FF84 = func_109980(0x173B);
    D_0015FF88 = func_109980(0x164A);
    D_0015FF90 = 0;
    func_10CB98(o, 0x18);
}
