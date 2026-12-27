/* RAC5 role
 * Symbol: func_0B69D8
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_109980 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B76F0
 */
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern char D_0015FF90;

struct Obj;
extern void func_10CB48(struct Obj *p);
extern int func_109980(int id);
extern void func_10CB98(struct Obj *p, int v);

void func_0B69D8(struct Obj *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1ACF);
    D_0015FF84 = func_109980(0x1758);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 0;
    func_10CB98(o, 0x18);
}
