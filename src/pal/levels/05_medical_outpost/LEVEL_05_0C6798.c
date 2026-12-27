/* RAC5 role
 * Symbol: func_0C6798
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C6728 sets D_001EFFB2. The busy path displays 0x1AA2 and func_12E620
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7510
 */
extern unsigned char D_001EFFB2;
extern unsigned char D_001EFF50;
extern int func_12E570(int a);
extern int func_12DE28(int id);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);
extern int func_12E620(void);
extern int func_12F160(void);
extern int func_12E708(void);
extern int func_0D6008(void);
extern void func_12E930(void);
extern int func_12E690(void);
extern void func_12E988(int value);
extern void func_131058(int *p, int a1);

void func_0C6798(int *o)
{
    if (D_001EFFB2 == 0) {
        func_131058(o, 0x1D);
        return;
    }
    if (func_12E570(1) != 0) {
        func_0D54F8(0, (const char *)(func_12DE28(0x1AA2)), 0, 0);
        func_0D5530(4);
        return;
    }
    if (func_12E620() == 0) {
        if (func_12F160() != 0) {
            D_001EFF50 = 0;
            func_12E708();
            func_0D6008();
        }
        func_131058(o, 0x1F);
    } else {
        func_12E930();
        func_12E690();
        func_131058(o, 0x11);
        return;
    }
    func_12E988(1);
}
