/* RAC5 role
 * Symbol: func_0C7610
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_12E570 keeps 0x1AB4 visible. When func_12E5F0 signals failure,
 *   D_001EFF30 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C8388
 */
extern unsigned char D_001EFF30;
extern int func_12E570(int a0);
extern int func_12DE28(int a0);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a0);
extern int func_12E5F0(void);
extern int func_12E690(void);
extern void func_12E930(void);
extern void func_12E988(int value);
extern void func_131058(int *p, int a1);
extern void func_131088(char *record);
extern int func_0D59E8(int key, int state, int arg);

void func_0C7610(char *obj)
{
    if (func_12E570(1) != 0) {
        func_0D54F8(0, (const char *)(func_12DE28(0x1AB4)), 0, 0);
        func_0D5530(4);
        return;
    }
    if (func_12E5F0() != 0) {
        if (D_001EFF30 != 0) {
            func_12E690();
            func_12E930();
            func_131058((int *)obj, 0x14);
        } else {
            func_0D59E8(2, 0x1AB7, 0x164B);
            func_12E690();
            func_12E930();
            func_12E988(1);
            func_131088(obj);
        }
    } else {
        func_131058((int *)obj, 8);
    }
}
