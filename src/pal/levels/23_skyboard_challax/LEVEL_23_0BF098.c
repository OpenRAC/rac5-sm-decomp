/* RAC5 role
 * Symbol: func_0BF098
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001D4010 cleared.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFDB0
 */
extern void func_126DF0(char *o);
extern int func_123C28(int key);
extern void func_126E40(char *o, int mode);
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned char D_001D4010;

void func_0BF098(char *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1AC8);
    D_001D4004 = func_123C28(0x1758);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 0;
    func_126E40(o, 0x18);
}
