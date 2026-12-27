/* RAC5 role
 * Symbol: func_0B6F68
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001AEC88 cleared.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7C60
 */
extern void func_111D48(char *o);
extern int func_10F330(int key);
extern void func_111D98(char *o, int mode);
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned char D_001AEC88;

void func_0B6F68(char *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1AC8);
    D_001AEC7C = func_10F330(0x1758);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 0;
    func_111D98(o, 0x18);
}
