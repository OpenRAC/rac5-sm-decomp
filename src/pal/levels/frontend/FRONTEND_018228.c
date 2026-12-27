/* RAC5 role
 * Symbol: func_018228
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0181B8 sets D_000304B2. The busy path displays 0x1AA2 and func_020668
 *   supplies the result.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0193A0
 */
extern unsigned char D_000304B2;
extern unsigned char D_00030454;
extern int func_0205B8(int a);
extern int func_01F778(int id);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a);
extern int func_020668(void);
extern int func_021188(void);
extern int func_020750(void);
extern int func_0158B0(void);
extern void func_020988(void);
extern int func_0206D8(void);
extern void func_0209E0(int value);
extern void func_0229A0(int *p, int a1);

void func_018228(int *o)
{
    if (D_000304B2 == 0) {
        func_0229A0(o, 0x1D);
        return;
    }
    if (func_0205B8(1) != 0) {
        func_0140E0(0, (const char *)(func_01F778(0x1AA2)), 0, 0);
        func_014118(4);
        return;
    }
    if (func_020668() == 0) {
        if (func_021188() != 0) {
            D_00030454 = 0;
            func_020750();
            func_0158B0();
        }
        func_0229A0(o, 0x1F);
    } else {
        func_020988();
        func_0206D8();
        func_0229A0(o, 0x11);
        return;
    }
    func_0209E0(1);
}
