/* RAC5 role
 * Symbol: func_0C6960
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001EFF90 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C76D8
 */
struct Obj;

extern char *D_001EFF80;
extern char *D_001EFF84;
extern char *D_001EFF88;
extern unsigned char D_001EFF90;

extern char *func_12DE28(int id);
extern void func_130FF0(struct Obj *o);
extern void func_131040(struct Obj *o, int a);

void func_0C6960(struct Obj *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1AC9);
    D_001EFF84 = func_12DE28(0x1758);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 0;
    func_131040(o, 0x18);
}
