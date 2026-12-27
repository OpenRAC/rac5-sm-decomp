/* RAC5 role
 * Symbol: func_0B8920
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B9618
 */
extern int D_001AED64;
extern char D_00279F08[];
extern int func_0010F330(int);
extern int func_00110460(void);
extern void func_000C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000C6680(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0B8920(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_001AED64 != 0) {
        a = func_00110460();
        buf = D_00279F08;
        b = func_0010F330(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_0010F330(0x173B);
        b = func_0010F330(0x1649);
        func_000C6648(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000C6680(10);
    } else {
        a = func_0010F330(0x1645);
        b = func_0010F330(0x173C);
        c = func_0010F330(0x1649);
        func_000C6648(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
