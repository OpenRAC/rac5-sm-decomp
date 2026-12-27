/* RAC5 role
 * Symbol: func_0C81F0
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C8180 sets D_00200C32. The busy path displays 0x1AA2 and func_132CA8
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8F78
 */
extern unsigned char D_00200C32;
extern unsigned char D_00200BD0;
extern int func_132BF8(int a);
extern int func_1324B0(int id);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);
extern int func_132CA8(void);
extern int func_1337E8(void);
extern int func_132D90(void);
extern int func_0D7A60(void);
extern void func_132FB8(void);
extern int func_132D18(void);
extern void func_133010(int value);
extern void func_1356E0(int *p, int a1);

void func_0C81F0(int *o)
{
    if (D_00200C32 == 0) {
        func_1356E0(o, 0x1D);
        return;
    }
    if (func_132BF8(1) != 0) {
        func_0D6F50(0, (const char *)(func_1324B0(0x1AA2)), 0, 0);
        func_0D6F88(4);
        return;
    }
    if (func_132CA8() == 0) {
        if (func_1337E8() != 0) {
            D_00200BD0 = 0;
            func_132D90();
            func_0D7A60();
        }
        func_1356E0(o, 0x1F);
    } else {
        func_132FB8();
        func_132D18();
        func_1356E0(o, 0x11);
        return;
    }
    func_133010(1);
}
