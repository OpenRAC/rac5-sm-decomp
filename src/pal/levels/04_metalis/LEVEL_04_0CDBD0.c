/* RAC5 role
 * Symbol: func_0CDBD0
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_0021A0D0 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE958
 */
struct Obj;

extern char *D_0021A0C0;
extern char *D_0021A0C4;
extern char *D_0021A0C8;
extern unsigned char D_0021A0D0;

extern char *func_13E930(int id);
extern void func_141AF8(struct Obj *o);
extern void func_141B48(struct Obj *o, int a);

void func_0CDBD0(struct Obj *o)
{
    func_141AF8(o);
    D_0021A0C0 = func_13E930(0x1AC9);
    D_0021A0C4 = func_13E930(0x1758);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 0;
    func_141B48(o, 0x18);
}
