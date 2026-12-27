/* RAC5 role
 * Symbol: func_0A8838
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0A87C8 sets D_001558B2. The busy path displays 0x1AA2 and func_0F1B70
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A9510
 */
extern unsigned char D_001558B2;
extern unsigned char D_00155850;
extern int func_0F1AC0(int a);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0F1B70(void);
extern int func_0F26B0(void);
extern int func_0F1C58(void);
extern int func_0B80A0(void);
extern void func_0F1E80(void);
extern int func_0F1BE0(void);
extern void func_0F1ED8(int value);
extern void func_0F45A8(int *p, int a1);

void func_0A8838(int *o)
{
    if (D_001558B2 == 0) {
        func_0F45A8(o, 0x1D);
        return;
    }
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0x1AA2)), 0, 0);
        func_0B75C8(4);
        return;
    }
    if (func_0F1B70() == 0) {
        if (func_0F26B0() != 0) {
            D_00155850 = 0;
            func_0F1C58();
            func_0B80A0();
        }
        func_0F45A8(o, 0x1F);
    } else {
        func_0F1E80();
        func_0F1BE0();
        func_0F45A8(o, 0x11);
        return;
    }
    func_0F1ED8(1);
}
