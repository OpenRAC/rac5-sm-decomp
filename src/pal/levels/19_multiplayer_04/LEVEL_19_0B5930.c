/* RAC5 role
 * Symbol: func_0B5930
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001AFE08 skips the card check in func_0B5770.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6628
 */
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern char D_001AFE08;

struct Obj {
    char pad00[0x10];
};

extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int id);
extern void func_112438(struct Obj *p, int v);

void func_0B5930(struct Obj *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1ACA);
    D_001AFDFC = func_10F9D0(0x173B);
    D_001AFE00 = func_10F9D0(0x164A);
    D_001AFE08 = 0;
    func_112438(o, 0x18);
}
