/* RAC5 role
 * Symbol: func_0CA418
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00214F10 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB1A0
 */
struct Obj;

extern char *D_00214F00;
extern char *D_00214F04;
extern char *D_00214F08;
extern unsigned char D_00214F10;

extern char *func_1354B0(int id);
extern void func_138678(struct Obj *o);
extern void func_1386C8(struct Obj *o, int a);

void func_0CA418(struct Obj *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1AC9);
    D_00214F04 = func_1354B0(0x1758);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 0;
    func_1386C8(o, 0x18);
}
