/* RAC5 role
 * Symbol: func_0CD788
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE510
 */
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern unsigned char D_0021A0D0;
extern void func_141AF8(void *p);
extern int func_13E930(int id);
extern void func_141B48(void *p, int a);

void func_0CD788(void *p)
{
    func_141AF8(p);
    D_0021A0C0 = func_13E930(0x1ACE);
    D_0021A0C4 = func_13E930(0x1AD0);
    D_0021A0C8 = func_13E930(0x1AD1);
    D_0021A0D0 = 1;
    func_141B48(p, 0x18);
}
