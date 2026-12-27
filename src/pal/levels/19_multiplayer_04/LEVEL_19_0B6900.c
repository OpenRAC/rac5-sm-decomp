/* RAC5 role
 * Symbol: func_0B6900
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_001AFE08 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B75F8
 */
struct Obj;

extern char *D_001AFDF8;
extern char *D_001AFDFC;
extern char *D_001AFE00;
extern unsigned char D_001AFE08;

extern char *func_10F9D0(int id);
extern void func_1123E8(struct Obj *o);
extern void func_112438(struct Obj *o, int a);

void func_0B6900(struct Obj *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1AC9);
    D_001AFDFC = func_10F9D0(0x1758);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 0;
    func_112438(o, 0x18);
}
