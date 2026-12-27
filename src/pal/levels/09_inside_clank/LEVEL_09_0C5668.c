/* RAC5 role
 * Symbol: func_0C5668
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001EAA10 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C63F0
 */
struct Obj;

extern char *D_001EAA00;
extern char *D_001EAA04;
extern char *D_001EAA08;
extern unsigned char D_001EAA10;

extern char *func_12B448(int id);
extern void func_12E610(struct Obj *o);
extern void func_12E660(struct Obj *o, int a);

void func_0C5668(struct Obj *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1AC9);
    D_001EAA04 = func_12B448(0x1758);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 0;
    func_12E660(o, 0x18);
}
