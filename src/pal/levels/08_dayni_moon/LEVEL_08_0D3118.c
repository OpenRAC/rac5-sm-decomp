/* RAC5 role
 * Symbol: func_0D3118
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0D30A8 sets D_00249AF2. The busy path displays 0x1AA2 and func_1441E0
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3EA0
 */
extern unsigned char D_00249AF2;
extern unsigned char D_00249A90;
extern int func_144130(int a);
extern int func_1439E8(int id);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);
extern int func_1441E0(void);
extern int func_144D20(void);
extern int func_1442C8(void);
extern int func_0E2A30(void);
extern void func_1444F0(void);
extern int func_144250(void);
extern void func_144548(int value);
extern void func_146C18(int *p, int a1);

void func_0D3118(int *o)
{
    if (D_00249AF2 == 0) {
        func_146C18(o, 0x1D);
        return;
    }
    if (func_144130(1) != 0) {
        func_0E1F10(0, (const char *)(func_1439E8(0x1AA2)), 0, 0);
        func_0E1F48(4);
        return;
    }
    if (func_1441E0() == 0) {
        if (func_144D20() != 0) {
            D_00249A90 = 0;
            func_1442C8();
            func_0E2A30();
        }
        func_146C18(o, 0x1F);
    } else {
        func_1444F0();
        func_144250();
        func_146C18(o, 0x11);
        return;
    }
    func_144548(1);
}
