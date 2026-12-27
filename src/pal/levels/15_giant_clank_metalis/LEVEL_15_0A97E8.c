/* RAC5 role
 * Symbol: func_0A97E8
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00155830 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_0F1B40 reports failure.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0AA4C0
 */
extern unsigned char D_00155830;
extern int func_0F1AC0(int a0);
extern int func_0F1378(int a0);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a0);
extern int func_0F1B40(void);
extern int func_0F1BE0(void);
extern void func_0F1E80(void);
extern void func_0F1ED8(int a0);
extern int func_0B7A80(int key, int state, int arg);
extern void func_0F45A8(int *p, int a1);
extern void func_0F45D8(char *record);

void func_0A97E8(int *o)
{
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0x1AB8)), 0, 0);
        func_0B75C8(4);
    } else if (func_0F1B40() != 0) {
        if (D_00155830 != 0) {
            func_0F1BE0();
            func_0F1E80();
            func_0F45A8(o, 0x16);
        } else {
            func_0B7A80(2, 0x1ABA, 0x164B);
            func_0F1BE0();
            func_0F1E80();
            func_0F1ED8(1);
            func_0F45D8((char *)o);
        }
    } else {
        func_0F45A8(o, 8);
    }
}
