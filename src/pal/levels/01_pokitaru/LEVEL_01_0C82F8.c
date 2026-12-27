/* RAC5 role
 * Symbol: func_0C82F8
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00200C10 cleared.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9080
 */
extern void func_135678(char *o);
extern int func_1324B0(int key);
extern void func_1356C8(char *o, int mode);
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned char D_00200C10;

void func_0C82F8(char *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1AC8);
    D_00200C04 = func_1324B0(0x1758);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 0;
    func_1356C8(o, 0x18);
}
