/* RAC5 role
 * Symbol: func_0A8A00
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00155890 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A96D8
 */
struct Obj;

extern char *D_00155880;
extern char *D_00155884;
extern char *D_00155888;
extern unsigned char D_00155890;

extern char *func_0F1378(int id);
extern void func_0F4540(struct Obj *o);
extern void func_0F4590(struct Obj *o, int a);

void func_0A8A00(struct Obj *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1AC9);
    D_00155884 = func_0F1378(0x1758);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 0;
    func_0F4590(o, 0x18);
}
