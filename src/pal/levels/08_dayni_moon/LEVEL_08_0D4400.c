/* RAC5 role
 * Symbol: func_0D4400
 * Name: ShowCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Offers text 0x1645 with choices 0x173C and 0x1649. In the alternate mode it
 *   formats 0x1922 and replaces the first choice with 0x173B.
 * Evidence: D_00200CE4 selects the branch that inserts the result of func_001336F8. The
 *   displayed quantity is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D5188
 */
extern int D_00249BA4;
extern char D_0037B138[];
extern int func_001439E8(int);
extern int func_00144C30(void);
extern void func_000E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_000E1F48(int);
extern int sprintf(char *buf, const char *fmt, int value);

void func_0D4400(void)
{
    int a;
    int b;
    int c;
    char *buf;

    if (D_00249BA4 != 0) {
        a = func_00144C30();
        buf = D_0037B138;
        b = func_001439E8(0x1922);
        sprintf(buf, (char *)b, a);
        a = func_001439E8(0x173B);
        b = func_001439E8(0x1649);
        func_000E1F10(3, (const char *)buf, (const char *)a, (const char *)b);
        func_000E1F48(10);
    } else {
        a = func_001439E8(0x1645);
        b = func_001439E8(0x173C);
        c = func_001439E8(0x1649);
        func_000E1F10(3, (const char *)a, (const char *)b, (const char *)c);
    }
}
