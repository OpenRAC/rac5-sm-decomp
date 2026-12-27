/* RAC5 role
 * Symbol: func_0A8940
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00155890 cleared.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A9618
 */
extern void func_0F4540(char *o);
extern int func_0F1378(int key);
extern void func_0F4590(char *o, int mode);
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned char D_00155890;

void func_0A8940(char *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1AC8);
    D_00155884 = func_0F1378(0x1758);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 0;
    func_0F4590(o, 0x18);
}
