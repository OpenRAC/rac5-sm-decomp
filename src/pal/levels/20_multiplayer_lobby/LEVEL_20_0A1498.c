/* RAC5 role
 * Symbol: func_0A1498
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00111368 cleared.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2120
 */
extern void func_0E4B30(char *o);
extern int func_0E2118(int key);
extern void func_0E4B80(char *o, int mode);
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern unsigned char D_00111368;

void func_0A1498(char *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1AC8);
    D_0011135C = func_0E2118(0x1758);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 0;
    func_0E4B80(o, 0x18);
}
