/* RAC5 role
 * Symbol: func_0C6318
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_12BB90 keeps 0x1AB4 visible. When func_12BC10 signals failure,
 *   D_001EA9B0 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C70A0
 */
extern unsigned char D_001EA9B0;
extern int func_12BB90(int a0);
extern int func_12B448(int a0);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a0);
extern int func_12BC10(void);
extern int func_12BCB0(void);
extern void func_12BF50(void);
extern void func_12BFA8(int value);
extern void func_12E678(int *p, int a1);
extern void func_12E6A8(char *record);
extern int func_0D46F0(int key, int state, int arg);

void func_0C6318(char *obj)
{
    if (func_12BB90(1) != 0) {
        func_0D4200(0, (const char *)(func_12B448(0x1AB4)), 0, 0);
        func_0D4238(4);
        return;
    }
    if (func_12BC10() != 0) {
        if (D_001EA9B0 != 0) {
            func_12BCB0();
            func_12BF50();
            func_12E678((int *)obj, 0x14);
        } else {
            func_0D46F0(2, 0x1AB7, 0x164B);
            func_12BCB0();
            func_12BF50();
            func_12BFA8(1);
            func_12E6A8(obj);
        }
    } else {
        func_12E678((int *)obj, 8);
    }
}
