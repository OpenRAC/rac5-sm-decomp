/* RAC5 role
 * Symbol: func_0CECF0
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CFA78
 */
extern int D_0021A1A4;
extern char D_003466B8[];
extern int func_0013E930(int);
extern int func_0013FB78(void);
extern void func_000DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000DC838(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0CECF0(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_0021A1A4 != 0) {
        a = func_0013FB78();
        buf = D_003466B8;
        b = func_0013E930(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_0013E930(0x173B);
        b = func_0013E930(0x1649);
        func_000DC800(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000DC838(10);
    } else {
        a = func_0013E930(0x1645);
        b = func_0013E930(0x173C);
        c = func_0013E930(0x1649);
        func_000DC800(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
