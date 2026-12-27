/* RAC5 role
 * Symbol: func_0C81A0
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00219290 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8F28
 */
struct Obj;

extern char *D_00219280;
extern char *D_00219284;
extern char *D_00219288;
extern unsigned char D_00219290;

extern char *func_130878(int id);
extern void func_133A40(struct Obj *o);
extern void func_133A90(struct Obj *o, int a);

void func_0C81A0(struct Obj *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1AC9);
    D_00219284 = func_130878(0x1758);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 0;
    func_133A90(o, 0x18);
}
