/* RAC5 role
 * Symbol: func_0BF158
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001D4010 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFE70
 */
struct Obj;

extern char *D_001D4000;
extern char *D_001D4004;
extern char *D_001D4008;
extern unsigned char D_001D4010;

extern char *func_123C28(int id);
extern void func_126DF0(struct Obj *o);
extern void func_126E40(struct Obj *o, int a);

void func_0BF158(struct Obj *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1AC9);
    D_001D4004 = func_123C28(0x1758);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 0;
    func_126E40(o, 0x18);
}
