/* RAC5 role
 * Symbol: func_0B5F40
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_001B0108 cleared.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6C38
 */
extern void func_1109F8(char *o);
extern int func_10DFE0(int key);
extern void func_110A48(char *o, int mode);
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned char D_001B0108;

void func_0B5F40(char *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1AC8);
    D_001B00FC = func_10DFE0(0x1758);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 0;
    func_110A48(o, 0x18);
}
