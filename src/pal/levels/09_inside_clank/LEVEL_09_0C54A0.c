/* RAC5 role
 * Symbol: func_0C54A0
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C5430 sets D_001EAA32. The busy path displays 0x1AA2 and func_12BC40
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6228
 */
extern unsigned char D_001EAA32;
extern unsigned char D_001EA9D0;
extern int func_12BB90(int a);
extern int func_12B448(int id);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);
extern int func_12BC40(void);
extern int func_12C780(void);
extern int func_12BD28(void);
extern int func_0D4D10(void);
extern void func_12BF50(void);
extern int func_12BCB0(void);
extern void func_12BFA8(int value);
extern void func_12E678(int *p, int a1);

void func_0C54A0(int *o)
{
    if (D_001EAA32 == 0) {
        func_12E678(o, 0x1D);
        return;
    }
    if (func_12BB90(1) != 0) {
        func_0D4200(0, (const char *)(func_12B448(0x1AA2)), 0, 0);
        func_0D4238(4);
        return;
    }
    if (func_12BC40() == 0) {
        if (func_12C780() != 0) {
            D_001EA9D0 = 0;
            func_12BD28();
            func_0D4D10();
        }
        func_12E678(o, 0x1F);
    } else {
        func_12BF50();
        func_12BCB0();
        func_12E678(o, 0x11);
        return;
    }
    func_12BFA8(1);
}
