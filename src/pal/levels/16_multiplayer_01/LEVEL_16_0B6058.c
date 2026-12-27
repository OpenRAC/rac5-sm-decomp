/* RAC5 role
 * Symbol: func_0B6058
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_001AEC88 skips the card check in func_0B5E98.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B6D50
 */
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern char D_001AEC88;

struct Obj {
    char pad00[0x10];
};

extern void func_111D48(struct Obj *p);
extern int func_10F330(int id);
extern void func_111D98(struct Obj *p, int v);

void func_0B6058(struct Obj *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1ACA);
    D_001AEC7C = func_10F330(0x173B);
    D_001AEC80 = func_10F330(0x164A);
    D_001AEC88 = 0;
    func_111D98(o, 0x18);
}
