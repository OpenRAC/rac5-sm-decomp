/* RAC5 role
 * Symbol: func_0B6568
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001A2288 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7260
 */
struct Obj;

extern char *D_001A2278;
extern char *D_001A227C;
extern char *D_001A2280;
extern unsigned char D_001A2288;

extern char *func_10E8A8(int id);
extern void func_1112C0(struct Obj *o);
extern void func_111310(struct Obj *o, int a);

void func_0B6568(struct Obj *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1AC9);
    D_001A227C = func_10E8A8(0x1758);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 0;
    func_111310(o, 0x18);
}
