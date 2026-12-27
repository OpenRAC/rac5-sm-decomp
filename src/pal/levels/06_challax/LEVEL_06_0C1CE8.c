/* RAC5 role
 * Symbol: func_0C1CE8
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001EFB10 skips the card check in func_0C1B28.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C2A60
 */
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern char D_001EFB10;

struct Obj {
    char pad00[0x10];
};

extern void func_12BD48(struct Obj *p);
extern int func_128B80(int id);
extern void func_12BD98(struct Obj *p, int v);

void func_0C1CE8(struct Obj *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1ACA);
    D_001EFB04 = func_128B80(0x173B);
    D_001EFB08 = func_128B80(0x164A);
    D_001EFB10 = 0;
    func_12BD98(o, 0x18);
}
