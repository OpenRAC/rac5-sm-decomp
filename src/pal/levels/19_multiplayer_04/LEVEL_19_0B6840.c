/* RAC5 role
 * Symbol: func_0B6840
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001AFE08 cleared.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7538
 */
extern void func_1123E8(char *o);
extern int func_10F9D0(int key);
extern void func_112438(char *o, int mode);
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned char D_001AFE08;

void func_0B6840(char *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1AC8);
    D_001AFDFC = func_10F9D0(0x1758);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 0;
    func_112438(o, 0x18);
}
