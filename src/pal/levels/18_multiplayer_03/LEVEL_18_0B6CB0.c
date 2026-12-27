/* RAC5 role
 * Symbol: func_0B6CB0
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_10E728 keeps 0x1AB4 visible. When func_10E7A8 signals failure,
 *   D_001B00A8 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B79A8
 */
extern unsigned char D_001B00A8;
extern int func_10E728(int a0);
extern int func_10DFE0(int a0);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a0);
extern int func_10E7A8(void);
extern int func_10E848(void);
extern void func_10EA20(void);
extern void func_10EA48(int value);
extern void func_110A60(int *p, int a1);
extern void func_110A90(char *record);
extern int func_0C5B10(int key, int state, int arg);

void func_0B6CB0(char *obj)
{
    if (func_10E728(1) != 0) {
        func_0C5620(0, (const char *)(func_10DFE0(0x1AB4)), 0, 0);
        func_0C5658(4);
        return;
    }
    if (func_10E7A8() != 0) {
        if (D_001B00A8 != 0) {
            func_10E848();
            func_10EA20();
            func_110A60((int *)obj, 0x14);
        } else {
            func_0C5B10(2, 0x1AB7, 0x164B);
            func_10E848();
            func_10EA20();
            func_10EA48(1);
            func_110A90(obj);
        }
    } else {
        func_110A60((int *)obj, 8);
    }
}
