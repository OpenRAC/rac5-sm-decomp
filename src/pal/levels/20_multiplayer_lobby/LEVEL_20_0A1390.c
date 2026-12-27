/* RAC5 role
 * Symbol: func_0A1390
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0A1320 sets D_0011138A. The busy path displays 0x1AA2 and func_0E2910
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2018
 */
extern unsigned char D_0011138A;
extern unsigned char D_00111328;
extern int func_0E2860(int a);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern int func_0E2910(void);
extern int func_0E3340(void);
extern int func_0E29E0(void);
extern int func_0B1688(void);
extern void func_0E2B58(void);
extern int func_0E2980(void);
extern void func_0E2B80(int value);
extern void func_0E4B98(int *p, int a1);

void func_0A1390(int *o)
{
    if (D_0011138A == 0) {
        func_0E4B98(o, 0x1D);
        return;
    }
    if (func_0E2860(1) != 0) {
        func_0B0B78(0, (const char *)(func_0E2118(0x1AA2)), 0, 0);
        func_0B0BB0(4);
        return;
    }
    if (func_0E2910() == 0) {
        if (func_0E3340() != 0) {
            D_00111328 = 0;
            func_0E29E0();
            func_0B1688();
        }
        func_0E4B98(o, 0x1F);
    } else {
        func_0E2B58();
        func_0E2980();
        func_0E4B98(o, 0x11);
        return;
    }
    func_0E2B80(1);
}
