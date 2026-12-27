/* RAC5 role
 * Symbol: func_0A96B0
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_0F1AC0 keeps 0x1AB4 visible. When func_0F1B40 signals failure,
 *   D_00155830 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0AA388
 */
extern unsigned char D_00155830;
extern int func_0F1AC0(int a0);
extern int func_0F1378(int a0);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a0);
extern int func_0F1B40(void);
extern int func_0F1BE0(void);
extern void func_0F1E80(void);
extern void func_0F1ED8(int value);
extern void func_0F45A8(int *p, int a1);
extern void func_0F45D8(char *record);
extern int func_0B7A80(int key, int state, int arg);

void func_0A96B0(char *obj)
{
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0x1AB4)), 0, 0);
        func_0B75C8(4);
        return;
    }
    if (func_0F1B40() != 0) {
        if (D_00155830 != 0) {
            func_0F1BE0();
            func_0F1E80();
            func_0F45A8((int *)obj, 0x14);
        } else {
            func_0B7A80(2, 0x1AB7, 0x164B);
            func_0F1BE0();
            func_0F1E80();
            func_0F1ED8(1);
            func_0F45D8(obj);
        }
    } else {
        func_0F45A8((int *)obj, 8);
    }
}
