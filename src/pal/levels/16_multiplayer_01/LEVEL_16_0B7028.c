/* RAC5 role
 * Symbol: func_0B7028
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001AEC88 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7D20
 */
struct Obj;

extern char *D_001AEC78;
extern char *D_001AEC7C;
extern char *D_001AEC80;
extern unsigned char D_001AEC88;

extern char *func_10F330(int id);
extern void func_111D48(struct Obj *o);
extern void func_111D98(struct Obj *o, int a);

void func_0B7028(struct Obj *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1AC9);
    D_001AEC7C = func_10F330(0x1758);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 0;
    func_111D98(o, 0x18);
}
