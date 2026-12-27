/* RAC5 role
 * Symbol: func_0B5598
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001A2288 skips the card check in func_0B53D8.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6290
 */
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern char D_001A2288;

struct Obj {
    char pad00[0x10];
};

extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int id);
extern void func_111310(struct Obj *p, int v);

void func_0B5598(struct Obj *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1ACA);
    D_001A227C = func_10E8A8(0x173B);
    D_001A2280 = func_10E8A8(0x164A);
    D_001A2288 = 0;
    func_111310(o, 0x18);
}
