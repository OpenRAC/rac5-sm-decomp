/* RAC5 role
 * Symbol: func_0B63A0
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0B6330 sets D_001A22AA. The busy path displays 0x1AA2 and func_10F0A0
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7098
 */
extern unsigned char D_001A22AA;
extern unsigned char D_001A2248;
extern int func_10EFF0(int a);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern int func_10F0A0(void);
extern int func_10FAD0(void);
extern int func_10F170(void);
extern int func_0C6698(void);
extern void func_10F2E8(void);
extern int func_10F110(void);
extern void func_10F310(int value);
extern void func_111328(int *p, int a1);

void func_0B63A0(int *o)
{
    if (D_001A22AA == 0) {
        func_111328(o, 0x1D);
        return;
    }
    if (func_10EFF0(1) != 0) {
        func_0C5B88(0, (const char *)(func_10E8A8(0x1AA2)), 0, 0);
        func_0C5BC0(4);
        return;
    }
    if (func_10F0A0() == 0) {
        if (func_10FAD0() != 0) {
            D_001A2248 = 0;
            func_10F170();
            func_0C6698();
        }
        func_111328(o, 0x1F);
    } else {
        func_10F2E8();
        func_10F110();
        func_111328(o, 0x11);
        return;
    }
    func_10F310(1);
}
