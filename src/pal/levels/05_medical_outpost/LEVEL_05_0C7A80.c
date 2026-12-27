/* RAC5 role
 * Symbol: func_0C7A80
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C87F8
 */
extern int D_001F0064;
extern char D_00317D78[];
extern int func_0012DE28(int);
extern int func_0012F070(void);
extern void func_000D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000D5530(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0C7A80(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_001F0064 != 0) {
        a = func_0012F070();
        buf = D_00317D78;
        b = func_0012DE28(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_0012DE28(0x173B);
        b = func_0012DE28(0x1649);
        func_000D54F8(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000D5530(10);
    } else {
        a = func_0012DE28(0x1645);
        b = func_0012DE28(0x173C);
        c = func_0012DE28(0x1649);
        func_000D54F8(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
