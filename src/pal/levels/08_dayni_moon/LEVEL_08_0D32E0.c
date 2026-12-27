/* RAC5 role
 * Symbol: func_0D32E0
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00249AD0 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4068
 */
struct Obj;

extern char *D_00249AC0;
extern char *D_00249AC4;
extern char *D_00249AC8;
extern unsigned char D_00249AD0;

extern char *func_1439E8(int id);
extern void func_146BB0(struct Obj *o);
extern void func_146C00(struct Obj *o, int a);

void func_0D32E0(struct Obj *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1AC9);
    D_00249AC4 = func_1439E8(0x1758);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 0;
    func_146C00(o, 0x18);
}
