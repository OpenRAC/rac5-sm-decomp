/* RAC5 role
 * Symbol: func_0B6DE8
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001B00A8 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_10E7A8 reports failure.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7AE0
 */
extern unsigned char D_001B00A8;
extern int func_10E728(int a0);
extern int func_10DFE0(int a0);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a0);
extern int func_10E7A8(void);
extern int func_10E848(void);
extern void func_10EA20(void);
extern void func_10EA48(int a0);
extern int func_0C5B10(int key, int state, int arg);
extern void func_110A60(int *p, int a1);
extern void func_110A90(char *record);

void func_0B6DE8(int *o)
{
    if (func_10E728(1) != 0) {
        func_0C5620(0, (const char *)(func_10DFE0(0x1AB8)), 0, 0);
        func_0C5658(4);
    } else if (func_10E7A8() != 0) {
        if (D_001B00A8 != 0) {
            func_10E848();
            func_10EA20();
            func_110A60(o, 0x16);
        } else {
            func_0C5B10(2, 0x1ABA, 0x164B);
            func_10E848();
            func_10EA20();
            func_10EA48(1);
            func_110A90((char *)o);
        }
    } else {
        func_110A60(o, 8);
    }
}
