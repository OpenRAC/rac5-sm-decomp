/* RAC5 role
 * Symbol: func_0C8828
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00209C10 skips the card check in func_0C8668.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C95B0
 */
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern char D_00209C10;

struct Obj {
    char pad00[0x10];
};

extern void func_1334F8(struct Obj *p);
extern int func_130310(int id);
extern void func_133548(struct Obj *p, int v);

void func_0C8828(struct Obj *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1ACA);
    D_00209C04 = func_130310(0x173B);
    D_00209C08 = func_130310(0x164A);
    D_00209C10 = 0;
    func_133548(o, 0x18);
}
