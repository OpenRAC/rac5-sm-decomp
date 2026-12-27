/* RAC5 role
 * Symbol: func_0A0588
 * Name: ConfirmSaveCancellation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to cancel saving and allow an answer even without a card.
 * Evidence: Text 0x1ACA warns about cancelling. The answers are Yes and No (0x173B and
 *   0x164A). Clearing D_00111368 skips the card check in func_0A03C8.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1210
 */
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern char D_00111368;

struct Obj {
    char pad00[0x10];
};

extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int id);
extern void func_0E4B80(struct Obj *p, int v);

void func_0A0588(struct Obj *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1ACA);
    D_0011135C = func_0E2118(0x173B);
    D_00111360 = func_0E2118(0x164A);
    D_00111368 = 0;
    func_0E4B80(o, 0x18);
}
