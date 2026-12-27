/* RAC5 role
 * Symbol: func_0CFAB0
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00215B70 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_139028 reports failure.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D0838
 */
extern unsigned char D_00215B70;
extern int func_138FA8(int a0);
extern int func_138860(int a0);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a0);
extern int func_139028(void);
extern int func_1390C8(void);
extern void func_139368(void);
extern void func_1393C0(int a0);
extern int func_0DDDD0(int key, int state, int arg);
extern void func_13BA90(int *p, int a1);
extern void func_13BAC0(char *record);

void func_0CFAB0(int *o)
{
    if (func_138FA8(1) != 0) {
        func_0DD8E0(0, (const char *)(func_138860(0x1AB8)), 0, 0);
        func_0DD918(4);
    } else if (func_139028() != 0) {
        if (D_00215B70 != 0) {
            func_1390C8();
            func_139368();
            func_13BA90(o, 0x16);
        } else {
            func_0DDDD0(2, 0x1ABA, 0x164B);
            func_1390C8();
            func_139368();
            func_1393C0(1);
            func_13BAC0((char *)o);
        }
    } else {
        func_13BA90(o, 8);
    }
}
