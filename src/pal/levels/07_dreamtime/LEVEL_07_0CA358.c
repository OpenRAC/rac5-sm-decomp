/* RAC5 role
 * Symbol: func_0CA358
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00214F10 cleared.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB0E0
 */
extern void func_138678(char *o);
extern int func_1354B0(int key);
extern void func_1386C8(char *o, int mode);
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned char D_00214F10;

void func_0CA358(char *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1AC8);
    D_00214F04 = func_1354B0(0x1758);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 0;
    func_1386C8(o, 0x18);
}
