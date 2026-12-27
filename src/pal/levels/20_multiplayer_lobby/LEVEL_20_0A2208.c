/* RAC5 role
 * Symbol: func_0A2208
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_0E2860 keeps 0x1AB4 visible. When func_0E28E0 signals failure,
 *   D_00111308 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2E90
 */
extern unsigned char D_00111308;
extern int func_0E2860(int a0);
extern int func_0E2118(int a0);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a0);
extern int func_0E28E0(void);
extern int func_0E2980(void);
extern void func_0E2B58(void);
extern void func_0E2B80(int value);
extern void func_0E4B98(int *p, int a1);
extern void func_0E4BC8(char *record);
extern int func_0B1068(int key, int state, int arg);

void func_0A2208(char *obj)
{
    if (func_0E2860(1) != 0) {
        func_0B0B78(0, (const char *)(func_0E2118(0x1AB4)), 0, 0);
        func_0B0BB0(4);
        return;
    }
    if (func_0E28E0() != 0) {
        if (D_00111308 != 0) {
            func_0E2980();
            func_0E2B58();
            func_0E4B98((int *)obj, 0x14);
        } else {
            func_0B1068(2, 0x1AB7, 0x164B);
            func_0E2980();
            func_0E2B58();
            func_0E2B80(1);
            func_0E4BC8(obj);
        }
    } else {
        func_0E4B98((int *)obj, 8);
    }
}
