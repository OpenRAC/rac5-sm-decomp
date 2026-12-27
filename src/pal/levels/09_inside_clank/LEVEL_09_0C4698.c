/* RAC5 role
 * Symbol: func_0C4698
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001EAA10 skips the card check in func_0C44D8.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5420
 */
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern char D_001EAA10;

struct Obj {
    char pad00[0x10];
};

extern void func_12E610(struct Obj *p);
extern int func_12B448(int id);
extern void func_12E660(struct Obj *p, int v);

void func_0C4698(struct Obj *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1ACA);
    D_001EAA04 = func_12B448(0x173B);
    D_001EAA08 = func_12B448(0x164A);
    D_001EAA10 = 0;
    func_12E660(o, 0x18);
}
