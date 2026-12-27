/* RAC5 role
 * Symbol: func_0C5990
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001EFF90 skips the card check in func_0C57D0.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6708
 */
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern char D_001EFF90;

struct Obj {
    char pad00[0x10];
};

extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int id);
extern void func_131040(struct Obj *p, int v);

void func_0C5990(struct Obj *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1ACA);
    D_001EFF84 = func_12DE28(0x173B);
    D_001EFF88 = func_12DE28(0x164A);
    D_001EFF90 = 0;
    func_131040(o, 0x18);
}
