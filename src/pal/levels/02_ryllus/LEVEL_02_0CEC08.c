/* RAC5 role
 * Symbol: func_0CEC08
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00215BD0 cleared.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF990
 */
extern void func_13BA28(char *o);
extern int func_138860(int key);
extern void func_13BA78(char *o, int mode);
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned char D_00215BD0;

void func_0CEC08(char *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1AC8);
    D_00215BC4 = func_138860(0x1758);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 0;
    func_13BA78(o, 0x18);
}
