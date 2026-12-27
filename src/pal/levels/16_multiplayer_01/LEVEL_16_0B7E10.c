/* RAC5 role
 * Symbol: func_0B7E10
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001AEC28 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_10FAF8 reports failure.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8B08
 */
extern unsigned char D_001AEC28;
extern int func_10FA78(int a0);
extern int func_10F330(int a0);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a0);
extern int func_10FAF8(void);
extern int func_10FB98(void);
extern void func_10FD70(void);
extern void func_10FD98(int a0);
extern int func_0C6B38(int key, int state, int arg);
extern void func_111DB0(int *p, int a1);
extern void func_111DE0(char *record);

void func_0B7E10(int *o)
{
    if (func_10FA78(1) != 0) {
        func_0C6648(0, (const char *)(func_10F330(0x1AB8)), 0, 0);
        func_0C6680(4);
    } else if (func_10FAF8() != 0) {
        if (D_001AEC28 != 0) {
            func_10FB98();
            func_10FD70();
            func_111DB0(o, 0x16);
        } else {
            func_0C6B38(2, 0x1ABA, 0x164B);
            func_10FB98();
            func_10FD70();
            func_10FD98(1);
            func_111DE0((char *)o);
        }
    } else {
        func_111DB0(o, 8);
    }
}
