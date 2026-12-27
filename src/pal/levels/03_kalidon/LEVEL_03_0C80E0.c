/* RAC5 role
 * Symbol: func_0C80E0
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00219290 cleared.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8E68
 */
extern void func_133A40(char *o);
extern int func_130878(int key);
extern void func_133A90(char *o, int mode);
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned char D_00219290;

void func_0C80E0(char *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1AC8);
    D_00219284 = func_130878(0x1758);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 0;
    func_133A90(o, 0x18);
}
