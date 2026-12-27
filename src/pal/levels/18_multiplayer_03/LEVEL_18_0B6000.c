/* RAC5 role
 * Symbol: func_0B6000
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001B0108 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6CF8
 */
struct Obj;

extern char *D_001B00F8;
extern char *D_001B00FC;
extern char *D_001B0100;
extern unsigned char D_001B0108;

extern char *func_10DFE0(int id);
extern void func_1109F8(struct Obj *o);
extern void func_110A48(struct Obj *o, int a);

void func_0B6000(struct Obj *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1AC9);
    D_001B00FC = func_10DFE0(0x1758);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 0;
    func_110A48(o, 0x18);
}
