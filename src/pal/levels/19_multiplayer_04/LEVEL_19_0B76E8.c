/* RAC5 role
 * Symbol: func_0B76E8
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001AFDA8 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_110198 reports failure.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B83E0
 */
extern unsigned char D_001AFDA8;
extern int func_110118(int a0);
extern int func_10F9D0(int a0);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a0);
extern int func_110198(void);
extern int func_110238(void);
extern void func_110410(void);
extern void func_110438(int a0);
extern int func_0C6410(int key, int state, int arg);
extern void func_112450(int *p, int a1);
extern void func_112480(char *record);

void func_0B76E8(int *o)
{
    if (func_110118(1) != 0) {
        func_0C5F20(0, (const char *)(func_10F9D0(0x1AB8)), 0, 0);
        func_0C5F58(4);
    } else if (func_110198() != 0) {
        if (D_001AFDA8 != 0) {
            func_110238();
            func_110410();
            func_112450(o, 0x16);
        } else {
            func_0C6410(2, 0x1ABA, 0x164B);
            func_110238();
            func_110410();
            func_110438(1);
            func_112480((char *)o);
        }
    } else {
        func_112450(o, 8);
    }
}
