/* RAC5 role
 * Symbol: func_0C1BC0
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001D1890 cleared.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C28E8
 */
extern void func_12B178(char *o);
extern int func_127FB0(int key);
extern void func_12B1C8(char *o, int mode);
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned char D_001D1890;

void func_0C1BC0(char *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1AC8);
    D_001D1884 = func_127FB0(0x1758);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 0;
    func_12B1C8(o, 0x18);
}
