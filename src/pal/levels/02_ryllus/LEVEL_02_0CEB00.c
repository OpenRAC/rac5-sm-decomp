/* RAC5 role
 * Symbol: func_0CEB00
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0CEA90 sets D_00215BF2. The busy path displays 0x1AA2 and func_139058
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF888
 */
extern unsigned char D_00215BF2;
extern unsigned char D_00215B90;
extern int func_138FA8(int a);
extern int func_138860(int id);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);
extern int func_139058(void);
extern int func_139B98(void);
extern int func_139140(void);
extern int func_0DE3F0(void);
extern void func_139368(void);
extern int func_1390C8(void);
extern void func_1393C0(int value);
extern void func_13BA90(int *p, int a1);

void func_0CEB00(int *o)
{
    if (D_00215BF2 == 0) {
        func_13BA90(o, 0x1D);
        return;
    }
    if (func_138FA8(1) != 0) {
        func_0DD8E0(0, (const char *)(func_138860(0x1AA2)), 0, 0);
        func_0DD918(4);
        return;
    }
    if (func_139058() == 0) {
        if (func_139B98() != 0) {
            D_00215B90 = 0;
            func_139140();
            func_0DE3F0();
        }
        func_13BA90(o, 0x1F);
    } else {
        func_139368();
        func_1390C8();
        func_13BA90(o, 0x11);
        return;
    }
    func_1393C0(1);
}
