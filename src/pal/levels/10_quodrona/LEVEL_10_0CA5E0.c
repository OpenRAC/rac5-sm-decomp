/* RAC5 role
 * Symbol: func_0CA5E0
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_00209BB0 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_130AD8 reports failure.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CB368
 */
extern unsigned char D_00209BB0;
extern int func_130A58(int a0);
extern int func_130310(int a0);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a0);
extern int func_130AD8(void);
extern int func_130B78(void);
extern void func_130E18(void);
extern void func_130E70(int a0);
extern int func_0D8880(int key, int state, int arg);
extern void func_133560(int *p, int a1);
extern void func_133590(char *record);

void func_0CA5E0(int *o)
{
    if (func_130A58(1) != 0) {
        func_0D8390(0, (const char *)(func_130310(0x1AB8)), 0, 0);
        func_0D83C8(4);
    } else if (func_130AD8() != 0) {
        if (D_00209BB0 != 0) {
            func_130B78();
            func_130E18();
            func_133560(o, 0x16);
        } else {
            func_0D8880(2, 0x1ABA, 0x164B);
            func_130B78();
            func_130E18();
            func_130E70(1);
            func_133590((char *)o);
        }
    } else {
        func_133560(o, 8);
    }
}
