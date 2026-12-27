/* RAC5 role
 * Symbol: func_0C8310
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_130878 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9098
 */
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern char D_00219290;

struct Obj;
extern void func_133A40(struct Obj *p);
extern int func_130878(int id);
extern void func_133A90(struct Obj *p, int v);

void func_0C8310(struct Obj *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1ACF);
    D_00219284 = func_130878(0x1758);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 0;
    func_133A90(o, 0x18);
}
