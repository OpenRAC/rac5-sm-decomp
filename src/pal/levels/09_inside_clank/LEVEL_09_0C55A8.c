/* RAC5 role
 * Symbol: func_0C55A8
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001EAA10 cleared.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6330
 */
extern void func_12E610(char *o);
extern int func_12B448(int key);
extern void func_12E660(char *o, int mode);
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned char D_001EAA10;

void func_0C55A8(char *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1AC8);
    D_001EAA04 = func_12B448(0x1758);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 0;
    func_12E660(o, 0x18);
}
