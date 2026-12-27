/* RAC5 role
 * Symbol: func_0B6120
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6E18
 */
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned char D_001A2288;
extern void func_1112C0(void *p);
extern int func_10E8A8(int id);
extern void func_111310(void *p, int a);

void func_0B6120(void *p)
{
    func_1112C0(p);
    D_001A2278 = func_10E8A8(0x1ACE);
    D_001A227C = func_10E8A8(0x1AD0);
    D_001A2280 = func_10E8A8(0x1AD1);
    D_001A2288 = 1;
    func_111310(p, 0x18);
}
