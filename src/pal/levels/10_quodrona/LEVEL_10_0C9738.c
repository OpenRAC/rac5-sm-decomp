/* RAC5 role
 * Symbol: func_0C9738
 * Name: PromptRetryAutosave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed autosave or cancel it even if the card is absent.
 * Evidence: Text 0x1AC8 describes an autosave failure. State 24 uses Retry (0x1758) and
 *   Cancel (0x1649) with D_00209C10 cleared.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA4C0
 */
extern void func_1334F8(char *o);
extern int func_130310(int key);
extern void func_133548(char *o, int mode);
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern unsigned char D_00209C10;

void func_0C9738(char *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1AC8);
    D_00209C04 = func_130310(0x1758);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 0;
    func_133548(o, 0x18);
}
