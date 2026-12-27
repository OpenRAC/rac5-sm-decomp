/* RAC5 role
 * Symbol: func_0D2E98
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3C20
 */
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned char D_00249AD0;
extern void func_146BB0(void *p);
extern int func_1439E8(int id);
extern void func_146C00(void *p, int a);

void func_0D2E98(void *p)
{
    func_146BB0(p);
    D_00249AC0 = func_1439E8(0x1ACE);
    D_00249AC4 = func_1439E8(0x1AD0);
    D_00249AC8 = func_1439E8(0x1AD1);
    D_00249AD0 = 1;
    func_146C00(p, 0x18);
}
