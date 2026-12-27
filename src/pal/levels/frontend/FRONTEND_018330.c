/* RAC5 role
 * Symbol: func_018330
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00030490 cleared.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0194A8
 */
extern void func_022938(char *o);
extern int func_01F778(int key);
extern void func_022988(char *o, int mode);
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned char D_00030490;

void func_018330(char *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1AC8);
    D_00030484 = func_01F778(0x1758);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 0;
    func_022988(o, 0x18);
}
