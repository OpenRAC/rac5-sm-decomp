/* RAC5 role
 * Symbol: func_0CECC8
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00215BD0 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CFA50
 */
struct Obj;

extern char *D_00215BC0;
extern char *D_00215BC4;
extern char *D_00215BC8;
extern unsigned char D_00215BD0;

extern char *func_138860(int id);
extern void func_13BA28(struct Obj *o);
extern void func_13BA78(struct Obj *o, int a);

void func_0CECC8(struct Obj *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1AC9);
    D_00215BC4 = func_138860(0x1758);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 0;
    func_13BA78(o, 0x18);
}
