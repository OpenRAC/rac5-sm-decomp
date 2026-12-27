/* RAC5 role
 * Symbol: func_0B6868
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_0015FF90 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7580
 */
struct Obj;

extern char *D_0015FF80;
extern char *D_0015FF84;
extern char *D_0015FF88;
extern unsigned char D_0015FF90;

extern char *func_109980(int id);
extern void func_10CB48(struct Obj *o);
extern void func_10CB98(struct Obj *o, int a);

void func_0B6868(struct Obj *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1AC9);
    D_0015FF84 = func_109980(0x1758);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 0;
    func_10CB98(o, 0x18);
}
