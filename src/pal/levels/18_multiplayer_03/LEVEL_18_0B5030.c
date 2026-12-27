/* RAC5 role
 * Symbol: func_0B5030
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001B0108 skips the card check in func_0B4E70.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B5D28
 */
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern char D_001B0108;

struct Obj {
    char pad00[0x10];
};

extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int id);
extern void func_110A48(struct Obj *p, int v);

void func_0B5030(struct Obj *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1ACA);
    D_001B00FC = func_10DFE0(0x173B);
    D_001B0100 = func_10DFE0(0x164A);
    D_001B0108 = 0;
    func_110A48(o, 0x18);
}
