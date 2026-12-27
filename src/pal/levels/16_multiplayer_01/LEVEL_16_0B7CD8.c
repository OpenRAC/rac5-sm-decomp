/* RAC5 role
 * Symbol: func_0B7CD8
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_10FA78 keeps 0x1AB4 visible. When func_10FAF8 signals failure,
 *   D_001AEC28 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B89D0
 */
extern unsigned char D_001AEC28;
extern int func_10FA78(int a0);
extern int func_10F330(int a0);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a0);
extern int func_10FAF8(void);
extern int func_10FB98(void);
extern void func_10FD70(void);
extern void func_10FD98(int value);
extern void func_111DB0(int *p, int a1);
extern void func_111DE0(char *record);
extern int func_0C6B38(int key, int state, int arg);

void func_0B7CD8(char *obj)
{
    if (func_10FA78(1) != 0) {
        func_0C6648(0, (const char *)(func_10F330(0x1AB4)), 0, 0);
        func_0C6680(4);
        return;
    }
    if (func_10FAF8() != 0) {
        if (D_001AEC28 != 0) {
            func_10FB98();
            func_10FD70();
            func_111DB0((int *)obj, 0x14);
        } else {
            func_0C6B38(2, 0x1AB7, 0x164B);
            func_10FB98();
            func_10FD70();
            func_10FD98(1);
            func_111DE0(obj);
        }
    } else {
        func_111DB0((int *)obj, 8);
    }
}
