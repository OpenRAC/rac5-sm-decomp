/* RAC5 role
 * Symbol: func_0C9630
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C95C0 sets D_00209C32. The busy path displays 0x1AA2 and func_130B08
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA3B8
 */
extern unsigned char D_00209C32;
extern unsigned char D_00209BD0;
extern int func_130A58(int a);
extern int func_130310(int id);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);
extern int func_130B08(void);
extern int func_131668(void);
extern int func_130BF0(void);
extern int func_0D8EA0(void);
extern void func_130E18(void);
extern int func_130B78(void);
extern void func_130E70(int value);
extern void func_133560(int *p, int a1);

void func_0C9630(int *o)
{
    if (D_00209C32 == 0) {
        func_133560(o, 0x1D);
        return;
    }
    if (func_130A58(1) != 0) {
        func_0D8390(0, (const char *)(func_130310(0x1AA2)), 0, 0);
        func_0D83C8(4);
        return;
    }
    if (func_130B08() == 0) {
        if (func_131668() != 0) {
            D_00209BD0 = 0;
            func_130BF0();
            func_0D8EA0();
        }
        func_133560(o, 0x1F);
    } else {
        func_130E18();
        func_130B78();
        func_133560(o, 0x11);
        return;
    }
    func_130E70(1);
}
