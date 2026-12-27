/* RAC5 role
 * Symbol: func_0C7748
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001EFF30 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_12E5F0 reports failure.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C84C0
 */
extern unsigned char D_001EFF30;
extern int func_12E570(int a0);
extern int func_12DE28(int a0);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a0);
extern int func_12E5F0(void);
extern int func_12E690(void);
extern void func_12E930(void);
extern void func_12E988(int a0);
extern int func_0D59E8(int key, int state, int arg);
extern void func_131058(int *p, int a1);
extern void func_131088(char *record);

void func_0C7748(int *o)
{
    if (func_12E570(1) != 0) {
        func_0D54F8(0, (const char *)(func_12DE28(0x1AB8)), 0, 0);
        func_0D5530(4);
    } else if (func_12E5F0() != 0) {
        if (D_001EFF30 != 0) {
            func_12E690();
            func_12E930();
            func_131058(o, 0x16);
        } else {
            func_0D59E8(2, 0x1ABA, 0x164B);
            func_12E690();
            func_12E930();
            func_12E988(1);
            func_131088((char *)o);
        }
    } else {
        func_131058(o, 8);
    }
}
