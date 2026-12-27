/* RAC5 role
 * Symbol: func_0CF978
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_138FA8 keeps 0x1AB4 visible. When func_139028 signals failure,
 *   D_00215B70 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D0700
 */
extern unsigned char D_00215B70;
extern int func_138FA8(int a0);
extern int func_138860(int a0);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a0);
extern int func_139028(void);
extern int func_1390C8(void);
extern void func_139368(void);
extern void func_1393C0(int value);
extern void func_13BA90(int *p, int a1);
extern void func_13BAC0(char *record);
extern int func_0DDDD0(int key, int state, int arg);

void func_0CF978(char *obj)
{
    if (func_138FA8(1) != 0) {
        func_0DD8E0(0, (const char *)(func_138860(0x1AB4)), 0, 0);
        func_0DD918(4);
        return;
    }
    if (func_139028() != 0) {
        if (D_00215B70 != 0) {
            func_1390C8();
            func_139368();
            func_13BA90((int *)obj, 0x14);
        } else {
            func_0DDDD0(2, 0x1AB7, 0x164B);
            func_1390C8();
            func_139368();
            func_1393C0(1);
            func_13BAC0(obj);
        }
    } else {
        func_13BA90((int *)obj, 8);
    }
}
