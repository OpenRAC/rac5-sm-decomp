/* RAC5 role
 * Symbol: func_0CDB10
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_0021A0D0 cleared.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE898
 */
extern void func_141AF8(char *o);
extern int func_13E930(int key);
extern void func_141B48(char *o, int mode);
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern unsigned char D_0021A0D0;

void func_0CDB10(char *o)
{
    func_141AF8(o);
    D_0021A0C0 = func_13E930(0x1AC8);
    D_0021A0C4 = func_13E930(0x1758);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 0;
    func_141B48(o, 0x18);
}
