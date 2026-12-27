/* RAC5 role
 * Symbol: func_0A9578
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00155830 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0AA250
 */
extern unsigned char D_00155830;

extern int func_0F1AC0(int arg);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0F1B40(void);
extern int func_0F1BE0(void);
extern void func_0F1E80(void);
extern void func_0F45A8(int *p, int a1);
extern int func_0B7A80(int key, int state, int arg);
extern void func_0F1ED8(int value);
extern void func_0F45D8(char *record);

void func_0A9578(int *o)
{
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0x1A9C)), 0, 0);
        func_0B75C8(4);
    } else if (func_0F1B40() != 0) {
        if (D_00155830 != 0) {
            func_0F1BE0();
            func_0F1E80();
            func_0F45A8(o, 0x15);
        } else {
            func_0B7A80(2, 0x1A9D, 0x164B);
            func_0F1BE0();
            func_0F1E80();
            func_0F1ED8(1);
            func_0F45D8((char *)o);
        }
    } else {
        func_0F1ED8(1);
        func_0F45A8(o, 0x1D);
    }
}
