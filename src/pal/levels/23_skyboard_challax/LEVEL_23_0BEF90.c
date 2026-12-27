/* RAC5 role
 * Symbol: func_0BEF90
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0BEF20 sets D_001D4032. The busy path displays 0x1AA2 and func_124420
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFCA8
 */
extern unsigned char D_001D4032;
extern unsigned char D_001D3FD0;
extern int func_124370(int a);
extern int func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_124420(void);
extern int func_124F60(void);
extern int func_124508(void);
extern int func_0CE890(void);
extern void func_124730(void);
extern int func_124490(void);
extern void func_124788(int value);
extern void func_126E58(int *p, int a1);

void func_0BEF90(int *o)
{
    if (D_001D4032 == 0) {
        func_126E58(o, 0x1D);
        return;
    }
    if (func_124370(1) != 0) {
        func_0CDD80(0, (const char *)(func_123C28(0x1AA2)), 0, 0);
        func_0CDDB8(4);
        return;
    }
    if (func_124420() == 0) {
        if (func_124F60() != 0) {
            D_001D3FD0 = 0;
            func_124508();
            func_0CE890();
        }
        func_126E58(o, 0x1F);
    } else {
        func_124730();
        func_124490();
        func_126E58(o, 0x11);
        return;
    }
    func_124788(1);
}
