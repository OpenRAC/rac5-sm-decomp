/* RAC5 role
 * Symbol: func_0C3DD8
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C4B50
 */
extern int D_001EFBE4;
extern char D_00318C38[];
extern int func_00128B80(int);
extern int func_00129DC8(void);
extern void func_000D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000D1888(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0C3DD8(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_001EFBE4 != 0) {
        a = func_00129DC8();
        buf = D_00318C38;
        b = func_00128B80(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_00128B80(0x173B);
        b = func_00128B80(0x1649);
        func_000D1850(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000D1888(10);
    } else {
        a = func_00128B80(0x1645);
        b = func_00128B80(0x173C);
        c = func_00128B80(0x1649);
        func_000D1850(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
