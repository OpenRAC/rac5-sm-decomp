/* RAC5 role
 * Symbol: func_0C73E8
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00200C10 skips the card check in func_0C7228.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8170
 */
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern char D_00200C10;

struct Obj {
    char pad00[0x10];
};

extern void func_135678(struct Obj *p);
extern int func_1324B0(int id);
extern void func_1356C8(struct Obj *p, int v);

void func_0C73E8(struct Obj *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1ACA);
    D_00200C04 = func_1324B0(0x173B);
    D_00200C08 = func_1324B0(0x164A);
    D_00200C10 = 0;
    func_1356C8(o, 0x18);
}
