/* RAC5 role
 * Symbol: func_0CE9B8
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_0021A070 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_13F0F8 reports failure.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CF740
 */
extern unsigned char D_0021A070;
extern int func_13F078(int a0);
extern int func_13E930(int a0);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a0);
extern int func_13F0F8(void);
extern int func_13F198(void);
extern void func_13F438(void);
extern void func_13F490(int a0);
extern int func_0DCD00(int key, int state, int arg);
extern void func_141B60(int *p, int a1);
extern void func_141B90(char *record);

void func_0CE9B8(int *o)
{
    if (func_13F078(1) != 0) {
        func_0DC800(0, (const char *)(func_13E930(0x1AB8)), 0, 0);
        func_0DC838(4);
    } else if (func_13F0F8() != 0) {
        if (D_0021A070 != 0) {
            func_13F198();
            func_13F438();
            func_141B60(o, 0x16);
        } else {
            func_0DCD00(2, 0x1ABA, 0x164B);
            func_13F198();
            func_13F438();
            func_13F490(1);
            func_141B90((char *)o);
        }
    } else {
        func_141B60(o, 8);
    }
}
