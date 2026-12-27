/* RAC5 role
 * Symbol: func_0B67A8
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_0015FF90 cleared.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B74C0
 */
extern void func_10CB48(char *o);
extern int func_109980(int key);
extern void func_10CB98(char *o, int mode);
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned char D_0015FF90;

void func_0B67A8(char *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1AC8);
    D_0015FF84 = func_109980(0x1758);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 0;
    func_10CB98(o, 0x18);
}
