/* RAC5 role
 * Symbol: func_0C2CB8
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001EFB10 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3A30
 */
struct Obj;

extern char *D_001EFB00;
extern char *D_001EFB04;
extern char *D_001EFB08;
extern unsigned char D_001EFB10;

extern char *func_128B80(int id);
extern void func_12BD48(struct Obj *o);
extern void func_12BD98(struct Obj *o, int a);

void func_0C2CB8(struct Obj *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1AC9);
    D_001EFB04 = func_128B80(0x1758);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 0;
    func_12BD98(o, 0x18);
}
