/* RAC5 role
 * Symbol: func_0B64A8
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001A2288 cleared.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B71A0
 */
extern void func_1112C0(char *o);
extern int func_10E8A8(int key);
extern void func_111310(char *o, int mode);
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned char D_001A2288;

void func_0B64A8(char *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1AC8);
    D_001A227C = func_10E8A8(0x1758);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 0;
    func_111310(o, 0x18);
}
