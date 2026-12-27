/* RAC5 role
 * Symbol: func_0B6738
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0B66C8 sets D_001AFE2A. The busy path displays 0x1AA2 and func_1101C8
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7430
 */
extern unsigned char D_001AFE2A;
extern unsigned char D_001AFDC8;
extern int func_110118(int a);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern int func_1101C8(void);
extern int func_110BF8(void);
extern int func_110298(void);
extern int func_0C6A30(void);
extern void func_110410(void);
extern int func_110238(void);
extern void func_110438(int value);
extern void func_112450(int *p, int a1);

void func_0B6738(int *o)
{
    if (D_001AFE2A == 0) {
        func_112450(o, 0x1D);
        return;
    }
    if (func_110118(1) != 0) {
        func_0C5F20(0, (const char *)(func_10F9D0(0x1AA2)), 0, 0);
        func_0C5F58(4);
        return;
    }
    if (func_1101C8() == 0) {
        if (func_110BF8() != 0) {
            D_001AFDC8 = 0;
            func_110298();
            func_0C6A30();
        }
        func_112450(o, 0x1F);
    } else {
        func_110410();
        func_110238();
        func_112450(o, 0x11);
        return;
    }
    func_110438(1);
}
