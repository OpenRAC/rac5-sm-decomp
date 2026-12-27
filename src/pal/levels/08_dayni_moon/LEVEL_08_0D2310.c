/* RAC5 role
 * Symbol: func_0D2310
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00249AD0 skips the card check in func_0D2150.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3098
 */
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern char D_00249AD0;

struct Obj {
    char pad00[0x10];
};

extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int id);
extern void func_146C00(struct Obj *p, int v);

void func_0D2310(struct Obj *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1ACA);
    D_00249AC4 = func_1439E8(0x173B);
    D_00249AC8 = func_1439E8(0x164A);
    D_00249AD0 = 0;
    func_146C00(o, 0x18);
}
