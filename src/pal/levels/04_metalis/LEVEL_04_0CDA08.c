/* RAC5 role
 * Symbol: func_0CDA08
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0CD998 sets D_0021A0F2. The busy path displays 0x1AA2 and func_13F128
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE790
 */
extern unsigned char D_0021A0F2;
extern unsigned char D_0021A090;
extern int func_13F078(int a);
extern int func_13E930(int id);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);
extern int func_13F128(void);
extern int func_13FC68(void);
extern int func_13F210(void);
extern int func_0DD320(void);
extern void func_13F438(void);
extern int func_13F198(void);
extern void func_13F490(int value);
extern void func_141B60(int *p, int a1);

void func_0CDA08(int *o)
{
    if (D_0021A0F2 == 0) {
        func_141B60(o, 0x1D);
        return;
    }
    if (func_13F078(1) != 0) {
        func_0DC800(0, (const char *)(func_13E930(0x1AA2)), 0, 0);
        func_0DC838(4);
        return;
    }
    if (func_13F128() == 0) {
        if (func_13FC68() != 0) {
            D_0021A090 = 0;
            func_13F210();
            func_0DD320();
        }
        func_141B60(o, 0x1F);
    } else {
        func_13F438();
        func_13F198();
        func_141B60(o, 0x11);
        return;
    }
    func_13F490(1);
}
