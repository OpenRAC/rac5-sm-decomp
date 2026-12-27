/* RAC5 role
 * Symbol: func_0B64B8
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B71B0
 */
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned char D_001AFE08;
extern void func_1123E8(void *p);
extern int func_10F9D0(int id);
extern void func_112438(void *p, int a);

void func_0B64B8(void *p)
{
    func_1123E8(p);
    D_001AFDF8 = func_10F9D0(0x1ACE);
    D_001AFDFC = func_10F9D0(0x1AD0);
    D_001AFE00 = func_10F9D0(0x1AD1);
    D_001AFE08 = 1;
    func_112438(p, 0x18);
}
