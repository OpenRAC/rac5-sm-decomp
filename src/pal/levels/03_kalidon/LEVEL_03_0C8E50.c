/* RAC5 role
 * Symbol: func_0C8E50
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_130FC0 keeps 0x1AB4 visible. When func_131040 signals failure,
 *   D_00219230 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9BD8
 */
extern unsigned char D_00219230;
extern int func_130FC0(int a0);
extern int func_130878(int a0);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a0);
extern int func_131040(void);
extern int func_1310E0(void);
extern void func_131380(void);
extern void func_1313D8(int value);
extern void func_133AA8(int *p, int a1);
extern void func_133AD8(char *record);
extern int func_0D7228(int key, int state, int arg);

void func_0C8E50(char *obj)
{
    if (func_130FC0(1) != 0) {
        func_0D6D38(0, (const char *)(func_130878(0x1AB4)), 0, 0);
        func_0D6D70(4);
        return;
    }
    if (func_131040() != 0) {
        if (D_00219230 != 0) {
            func_1310E0();
            func_131380();
            func_133AA8((int *)obj, 0x14);
        } else {
            func_0D7228(2, 0x1AB7, 0x164B);
            func_1310E0();
            func_131380();
            func_1313D8(1);
            func_133AD8(obj);
        }
    } else {
        func_133AA8((int *)obj, 8);
    }
}
