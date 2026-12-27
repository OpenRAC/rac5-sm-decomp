/* RAC5 role
 * Symbol: func_0190D8
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_0205B8 keeps 0x1AB4 visible. When func_020638 signals failure,
 *   D_00030438 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A250
 */
extern unsigned char D_00030438;
extern int func_0205B8(int a0);
extern int func_01F778(int a0);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a0);
extern int func_020638(void);
extern int func_0206D8(void);
extern void func_020988(void);
extern void func_0209E0(int value);
extern void func_0229A0(int *p, int a1);
extern void func_0229D0(char *record);
extern int func_015308(int key, int state, int arg);

void func_0190D8(char *obj)
{
    if (func_0205B8(1) != 0) {
        func_0140E0(0, (const char *)(func_01F778(0x1AB4)), 0, 0);
        func_014118(4);
        return;
    }
    if (func_020638() != 0) {
        if (D_00030438 != 0) {
            func_0206D8();
            func_020988();
            func_0229A0((int *)obj, 0x14);
        } else {
            func_015308(2, 0x1AB7, 0x164B);
            func_0206D8();
            func_020988();
            func_0209E0(1);
            func_0229D0(obj);
        }
    } else {
        func_0229A0((int *)obj, 8);
    }
}
