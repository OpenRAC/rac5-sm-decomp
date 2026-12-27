/* RAC5 role
 * Symbol: func_0CA4A8
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_130A58 keeps 0x1AB4 visible. When func_130AD8 signals failure,
 *   D_00209BB0 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CB230
 */
extern unsigned char D_00209BB0;
extern int func_130A58(int a0);
extern int func_130310(int a0);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a0);
extern int func_130AD8(void);
extern int func_130B78(void);
extern void func_130E18(void);
extern void func_130E70(int value);
extern void func_133560(int *p, int a1);
extern void func_133590(char *record);
extern int func_0D8880(int key, int state, int arg);

void func_0CA4A8(char *obj)
{
    if (func_130A58(1) != 0) {
        func_0D8390(0, (const char *)(func_130310(0x1AB4)), 0, 0);
        func_0D83C8(4);
        return;
    }
    if (func_130AD8() != 0) {
        if (D_00209BB0 != 0) {
            func_130B78();
            func_130E18();
            func_133560((int *)obj, 0x14);
        } else {
            func_0D8880(2, 0x1AB7, 0x164B);
            func_130B78();
            func_130E18();
            func_130E70(1);
            func_133590(obj);
        }
    } else {
        func_133560((int *)obj, 8);
    }
}
