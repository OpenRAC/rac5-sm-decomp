/* RAC5 role
 * Symbol: func_0B75B0
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_110118 keeps 0x1AB4 visible. When func_110198 signals failure,
 *   D_001AFDA8 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B82A8
 */
extern unsigned char D_001AFDA8;
extern int func_110118(int a0);
extern int func_10F9D0(int a0);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a0);
extern int func_110198(void);
extern int func_110238(void);
extern void func_110410(void);
extern void func_110438(int value);
extern void func_112450(int *p, int a1);
extern void func_112480(char *record);
extern int func_0C6410(int key, int state, int arg);

void func_0B75B0(char *obj)
{
    if (func_110118(1) != 0) {
        func_0C5F20(0, (const char *)(func_10F9D0(0x1AB4)), 0, 0);
        func_0C5F58(4);
        return;
    }
    if (func_110198() != 0) {
        if (D_001AFDA8 != 0) {
            func_110238();
            func_110410();
            func_112450((int *)obj, 0x14);
        } else {
            func_0C6410(2, 0x1AB7, 0x164B);
            func_110238();
            func_110410();
            func_110438(1);
            func_112480(obj);
        }
    } else {
        func_112450((int *)obj, 8);
    }
}
