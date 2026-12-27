/* RAC5 role
 * Symbol: func_0CE880
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_13F078 keeps 0x1AB4 visible. When func_13F0F8 signals failure,
 *   D_0021A070 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CF608
 */
extern unsigned char D_0021A070;
extern int func_13F078(int a0);
extern int func_13E930(int a0);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a0);
extern int func_13F0F8(void);
extern int func_13F198(void);
extern void func_13F438(void);
extern void func_13F490(int value);
extern void func_141B60(int *p, int a1);
extern void func_141B90(char *record);
extern int func_0DCD00(int key, int state, int arg);

void func_0CE880(char *obj)
{
    if (func_13F078(1) != 0) {
        func_0DC800(0, (const char *)(func_13E930(0x1AB4)), 0, 0);
        func_0DC838(4);
        return;
    }
    if (func_13F0F8() != 0) {
        if (D_0021A070 != 0) {
            func_13F198();
            func_13F438();
            func_141B60((int *)obj, 0x14);
        } else {
            func_0DCD00(2, 0x1AB7, 0x164B);
            func_13F198();
            func_13F438();
            func_13F490(1);
            func_141B90(obj);
        }
    } else {
        func_141B60((int *)obj, 8);
    }
}
