/* RAC5 role
 * Symbol: func_0C7FD8
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C7F68 sets D_002192B2. The busy path displays 0x1AA2 and func_131070
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8D60
 */
extern unsigned char D_002192B2;
extern unsigned char D_00219250;
extern int func_130FC0(int a);
extern int func_130878(int id);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a);
extern int func_131070(void);
extern int func_131BB0(void);
extern int func_131158(void);
extern int func_0D7848(void);
extern void func_131380(void);
extern int func_1310E0(void);
extern void func_1313D8(int value);
extern void func_133AA8(int *p, int a1);

void func_0C7FD8(int *o)
{
    if (D_002192B2 == 0) {
        func_133AA8(o, 0x1D);
        return;
    }
    if (func_130FC0(1) != 0) {
        func_0D6D38(0, (const char *)(func_130878(0x1AA2)), 0, 0);
        func_0D6D70(4);
        return;
    }
    if (func_131070() == 0) {
        if (func_131BB0() != 0) {
            D_00219250 = 0;
            func_131158();
            func_0D7848();
        }
        func_133AA8(o, 0x1F);
    } else {
        func_131380();
        func_1310E0();
        func_133AA8(o, 0x11);
        return;
    }
    func_1313D8(1);
}
