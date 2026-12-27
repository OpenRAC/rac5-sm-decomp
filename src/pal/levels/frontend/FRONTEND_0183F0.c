/* RAC5 role
 * Symbol: func_0183F0
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00030490 lets the prompt survive card removal.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019568
 */
struct Obj;

extern char *D_00030480;
extern char *D_00030484;
extern char *D_00030488;
extern unsigned char D_00030490;

extern char *func_01F778(int id);
extern void func_022938(struct Obj *o);
extern void func_022988(struct Obj *o, int a);

void func_0183F0(struct Obj *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1AC9);
    D_00030484 = func_01F778(0x1758);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 0;
    func_022988(o, 0x18);
}
