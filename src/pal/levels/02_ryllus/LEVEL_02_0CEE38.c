/* RAC5 role
 * Symbol: func_0CEE38
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_138860 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CFBC0
 */
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern char D_00215BD0;

struct Obj;
extern void func_13BA28(struct Obj *p);
extern int func_138860(int id);
extern void func_13BA78(struct Obj *p, int v);

void func_0CEE38(struct Obj *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1ACF);
    D_00215BC4 = func_138860(0x1758);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 0;
    func_13BA78(o, 0x18);
}
