/* RAC5 role
 * Symbol: func_0A1558
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00111368 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A21E0
 */
struct Obj;

extern char *D_00111358;
extern char *D_0011135C;
extern char *D_00111360;
extern unsigned char D_00111368;

extern char *func_0E2118(int id);
extern void func_0E4B30(struct Obj *o);
extern void func_0E4B80(struct Obj *o, int a);

void func_0A1558(struct Obj *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1AC9);
    D_0011135C = func_0E2118(0x1758);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 0;
    func_0E4B80(o, 0x18);
}
