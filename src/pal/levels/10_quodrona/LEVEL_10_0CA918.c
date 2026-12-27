/* RAC5 role
 * Symbol: func_0CA918
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CB6A0
 */
extern int D_00209CE4;
extern char D_003352B8[];
extern int func_00130310(int);
extern int func_00131578(void);
extern void func_000D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000D83C8(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0CA918(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_00209CE4 != 0) {
        a = func_00131578();
        buf = D_003352B8;
        b = func_00130310(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_00130310(0x173B);
        b = func_00130310(0x1649);
        func_000D8390(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000D83C8(10);
    } else {
        a = func_00130310(0x1645);
        b = func_00130310(0x173C);
        c = func_00130310(0x1649);
        func_000D8390(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
