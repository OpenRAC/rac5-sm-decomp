/* RAC5 role
 * Symbol: func_0D3220
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00249AD0 cleared.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3FA8
 */
extern void func_146BB0(char *o);
extern int func_1439E8(int key);
extern void func_146C00(char *o, int mode);
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned char D_00249AD0;

void func_0D3220(char *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1AC8);
    D_00249AC4 = func_1439E8(0x1758);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 0;
    func_146C00(o, 0x18);
}
