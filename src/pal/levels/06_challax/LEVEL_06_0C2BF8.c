/* RAC5 role
 * Symbol: func_0C2BF8
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001EFB10 cleared.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3970
 */
extern void func_12BD48(char *o);
extern int func_128B80(int key);
extern void func_12BD98(char *o, int mode);
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned char D_001EFB10;

void func_0C2BF8(char *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1AC8);
    D_001EFB04 = func_128B80(0x1758);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 0;
    func_12BD98(o, 0x18);
}
