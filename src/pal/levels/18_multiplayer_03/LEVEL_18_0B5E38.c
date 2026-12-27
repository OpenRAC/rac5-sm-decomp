/* RAC5 role
 * Symbol: func_0B5E38
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0B5DC8 sets D_001B012A. The busy path displays 0x1AA2 and func_10E7D8
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6B30
 */
extern unsigned char D_001B012A;
extern unsigned char D_001B00C8;
extern int func_10E728(int a);
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_10E7D8(void);
extern int func_10F208(void);
extern int func_10E8A8(void);
extern int func_0C6130(void);
extern void func_10EA20(void);
extern int func_10E848(void);
extern void func_10EA48(int value);
extern void func_110A60(int *p, int a1);

void func_0B5E38(int *o)
{
    if (D_001B012A == 0) {
        func_110A60(o, 0x1D);
        return;
    }
    if (func_10E728(1) != 0) {
        func_0C5620(0, (const char *)(func_10DFE0(0x1AA2)), 0, 0);
        func_0C5658(4);
        return;
    }
    if (func_10E7D8() == 0) {
        if (func_10F208() != 0) {
            D_001B00C8 = 0;
            func_10E8A8();
            func_0C6130();
        }
        func_110A60(o, 0x1F);
    } else {
        func_10EA20();
        func_10E848();
        func_110A60(o, 0x11);
        return;
    }
    func_10EA48(1);
}
