/* RAC5 role
 * Symbol: func_0C6788
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C7510
 */
extern int D_001EAAE4;
extern char D_00313638[];
extern int func_0012B448(int);
extern int func_0012C690(void);
extern void func_000D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000D4238(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0C6788(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_001EAAE4 != 0) {
        a = func_0012C690();
        buf = D_00313638;
        b = func_0012B448(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_0012B448(0x173B);
        b = func_0012B448(0x1649);
        func_000D4200(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000D4238(10);
    } else {
        a = func_0012B448(0x1645);
        b = func_0012B448(0x173C);
        c = func_0012B448(0x1649);
        func_000D4200(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
