/* RAC5 role
 * Symbol: func_0CDCF8
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00215BD0 skips the card check in func_0CDB38.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CEA80
 */
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern char D_00215BD0;

struct Obj {
    char pad00[0x10];
};

extern void func_13BA28(struct Obj *p);
extern int func_138860(int id);
extern void func_13BA78(struct Obj *p, int v);

void func_0CDCF8(struct Obj *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1ACA);
    D_00215BC4 = func_138860(0x173B);
    D_00215BC8 = func_138860(0x164A);
    D_00215BD0 = 0;
    func_13BA78(o, 0x18);
}
