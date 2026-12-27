/* RAC5 role
 * Symbol: func_0C9448
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00214F10 skips the card check in func_0C9288.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA1D0
 */
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern char D_00214F10;

struct Obj {
    char pad00[0x10];
};

extern void func_138678(struct Obj *p);
extern int func_1354B0(int id);
extern void func_1386C8(struct Obj *p, int v);

void func_0C9448(struct Obj *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1ACA);
    D_00214F04 = func_1354B0(0x173B);
    D_00214F08 = func_1354B0(0x164A);
    D_00214F10 = 0;
    func_1386C8(o, 0x18);
}
