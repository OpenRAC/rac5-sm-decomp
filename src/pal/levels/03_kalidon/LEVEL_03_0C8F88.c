/* RAC5 role
 * Symbol: func_0C8F88
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00219230 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_131040 reports failure.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9D10
 */
extern unsigned char D_00219230;
extern int func_130FC0(int a0);
extern int func_130878(int a0);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a0);
extern int func_131040(void);
extern int func_1310E0(void);
extern void func_131380(void);
extern void func_1313D8(int a0);
extern int func_0D7228(int key, int state, int arg);
extern void func_133AA8(int *p, int a1);
extern void func_133AD8(char *record);

void func_0C8F88(int *o)
{
    if (func_130FC0(1) != 0) {
        func_0D6D38(0, (const char *)(func_130878(0x1AB8)), 0, 0);
        func_0D6D70(4);
    } else if (func_131040() != 0) {
        if (D_00219230 != 0) {
            func_1310E0();
            func_131380();
            func_133AA8(o, 0x16);
        } else {
            func_0D7228(2, 0x1ABA, 0x164B);
            func_1310E0();
            func_131380();
            func_1313D8(1);
            func_133AD8((char *)o);
        }
    } else {
        func_133AA8(o, 8);
    }
}
