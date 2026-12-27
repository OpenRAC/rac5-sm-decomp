/* RAC5 role
 * Symbol: func_0B66A0
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0B6630 sets D_0015FFB2. The busy path displays 0x1AA2 and func_10A178
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B73B8
 */
extern unsigned char D_0015FFB2;
extern unsigned char D_0015FF50;
extern int func_10A0C8(int a);
extern int func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_10A178(void);
extern int func_10ACB8(void);
extern int func_10A260(void);
extern int func_0C5FA0(void);
extern void func_10A488(void);
extern int func_10A1E8(void);
extern void func_10A4E0(int value);
extern void func_10CBB0(int *p, int a1);

void func_0B66A0(int *o)
{
    if (D_0015FFB2 == 0) {
        func_10CBB0(o, 0x1D);
        return;
    }
    if (func_10A0C8(1) != 0) {
        func_0C5490(0, (const char *)(func_109980(0x1AA2)), 0, 0);
        func_0C54C8(4);
        return;
    }
    if (func_10A178() == 0) {
        if (func_10ACB8() != 0) {
            D_0015FF50 = 0;
            func_10A260();
            func_0C5FA0();
        }
        func_10CBB0(o, 0x1F);
    } else {
        func_10A488();
        func_10A1E8();
        func_10CBB0(o, 0x11);
        return;
    }
    func_10A4E0(1);
}
