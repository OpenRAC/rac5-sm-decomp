/* RAC5 role
 * Symbol: func_0A2E50
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A3AD8
 */
extern int D_00111444;
extern char D_0019D748[];
extern int func_000E2118(int);
extern int func_000E3248(void);
extern void func_000B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000B0BB0(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0A2E50(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_00111444 != 0) {
        a = func_000E3248();
        buf = D_0019D748;
        b = func_000E2118(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_000E2118(0x173B);
        b = func_000E2118(0x1649);
        func_000B0B78(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000B0BB0(10);
    } else {
        a = func_000E2118(0x1645);
        b = func_000E2118(0x173C);
        c = func_000E2118(0x1649);
        func_000B0B78(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
