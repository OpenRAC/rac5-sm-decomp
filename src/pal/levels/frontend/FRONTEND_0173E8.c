/* RAC5 role
 * Symbol: func_0173E8
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00030490 skips the card check in func_017228.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018560
 */
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern char D_00030490;

struct Obj {
    char pad00[0x10];
};

extern void func_022938(struct Obj *p);
extern int func_01F778(int id);
extern void func_022988(struct Obj *p, int v);

void func_0173E8(struct Obj *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1ACA);
    D_00030484 = func_01F778(0x173B);
    D_00030488 = func_01F778(0x164A);
    D_00030490 = 0;
    func_022988(o, 0x18);
}
