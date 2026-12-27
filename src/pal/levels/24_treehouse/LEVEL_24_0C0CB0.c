/* RAC5 role
 * Symbol: func_0C0CB0
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001D1890 skips the card check in func_0C0AF0.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C19D8
 */
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern char D_001D1890;

struct Obj {
    char pad00[0x10];
};

extern void func_12B178(struct Obj *p);
extern int func_127FB0(int id);
extern void func_12B1C8(struct Obj *p, int v);

void func_0C0CB0(struct Obj *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1ACA);
    D_001D1884 = func_127FB0(0x173B);
    D_001D1888 = func_127FB0(0x164A);
    D_001D1890 = 0;
    func_12B1C8(o, 0x18);
}
