/* RAC5 role
 * Symbol: func_0A7A30
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00155890 skips the card check in func_0A7870.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A8708
 */
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern char D_00155890;

struct Obj {
    char pad00[0x10];
};

extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int id);
extern void func_0F4590(struct Obj *p, int v);

void func_0A7A30(struct Obj *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1ACA);
    D_00155884 = func_0F1378(0x173B);
    D_00155888 = func_0F1378(0x164A);
    D_00155890 = 0;
    func_0F4590(o, 0x18);
}
