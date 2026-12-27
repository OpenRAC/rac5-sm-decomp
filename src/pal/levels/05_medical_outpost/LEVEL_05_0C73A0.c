/* RAC5 role
 * Symbol: func_0C73A0
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_12E620 reads the result after func_12E570 clears. Only the zero path
 *   calls func_019E40 with the value from func_026A80.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C8118
 */
extern unsigned char D_001EFF48;
extern unsigned char D_001DE79C;

extern int func_12E570(int a);
extern int func_12DE28(int id);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);
extern int func_12E620(void);
extern int func_0D59E8(int a, int b, int c);
extern int func_12E690(void);
extern void func_12E930(void);
extern void func_131058(int *p, int a);
extern void func_12E988(int a);
extern void func_026F78(void);
extern int func_12EAF8(int a, int unused);
extern int func_12E708(void);
extern void func_026830(void);
extern int func_026A80(void);
extern int func_019E40(int a, int b);
extern void func_131088(int *p);

void func_0C73A0(int *p)
{
    if (func_12E570(1) != 0) {
        func_0D54F8(0, (const char *)(func_12DE28(0x1AB0)), 0, 0);
        func_0D5530(4);
    } else if (func_12E620() != 0) {
        func_0D59E8(2, 0x1AAF, 0x164B);
        func_12E690();
        func_12E930();
        D_001EFF48 = 1;
        func_131058(p, 0x1E);
        func_12E988(1);
    } else {
        func_026F78();
        func_12EAF8(0, 1);
        D_001DE79C = 0;
        func_12E708();
        func_026830();
        func_019E40(func_026A80(), 0);
        func_12E988(1);
        func_131088(p);
    }
}
