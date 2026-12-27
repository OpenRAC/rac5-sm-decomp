/* RAC5 role
 * Symbol: func_0B5BB8
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B68B0
 */
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned char D_001B0108;
extern void func_1109F8(void *p);
extern int func_10DFE0(int id);
extern void func_110A48(void *p, int a);

void func_0B5BB8(void *p)
{
    func_1109F8(p);
    D_001B00F8 = func_10DFE0(0x1ACE);
    D_001B00FC = func_10DFE0(0x1AD0);
    D_001B0100 = func_10DFE0(0x1AD1);
    D_001B0108 = 1;
    func_110A48(p, 0x18);
}
