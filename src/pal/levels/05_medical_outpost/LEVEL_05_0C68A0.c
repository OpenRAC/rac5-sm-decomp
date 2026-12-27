/* RAC5 role
 * Symbol: func_0C68A0
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001EFF90 cleared.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7618
 */
extern void func_130FF0(char *o);
extern int func_12DE28(int key);
extern void func_131040(char *o, int mode);
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned char D_001EFF90;

void func_0C68A0(char *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1AC8);
    D_001EFF84 = func_12DE28(0x1758);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 0;
    func_131040(o, 0x18);
}
