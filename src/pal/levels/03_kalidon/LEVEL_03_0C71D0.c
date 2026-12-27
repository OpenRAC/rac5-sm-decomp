/* RAC5 role
 * Symbol: func_0C71D0
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00219290 skips the card check in func_0C7010.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C7F58
 */
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern char D_00219290;

struct Obj {
    char pad00[0x10];
};

extern void func_133A40(struct Obj *p);
extern int func_130878(int id);
extern void func_133A90(struct Obj *p, int v);

void func_0C71D0(struct Obj *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1ACA);
    D_00219284 = func_130878(0x173B);
    D_00219288 = func_130878(0x164A);
    D_00219290 = 0;
    func_133A90(o, 0x18);
}
