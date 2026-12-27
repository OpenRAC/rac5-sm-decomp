/* RAC5 role
 * Symbol: func_0C1C80
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001D1890 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C29A8
 */
struct Obj;

extern char *D_001D1880;
extern char *D_001D1884;
extern char *D_001D1888;
extern unsigned char D_001D1890;

extern char *func_127FB0(int id);
extern void func_12B178(struct Obj *o);
extern void func_12B1C8(struct Obj *o, int a);

void func_0C1C80(struct Obj *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1AC9);
    D_001D1884 = func_127FB0(0x1758);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 0;
    func_12B1C8(o, 0x18);
}
