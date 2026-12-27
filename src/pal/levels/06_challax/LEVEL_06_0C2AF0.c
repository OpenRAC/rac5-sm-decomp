/* RAC5 role
 * Symbol: func_0C2AF0
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C2A80 sets D_001EFB32. The busy path displays 0x1AA2 and func_129378
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3868
 */
extern unsigned char D_001EFB32;
extern unsigned char D_001EFAD0;
extern int func_1292C8(int a);
extern int func_128B80(int id);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);
extern int func_129378(void);
extern int func_129EB8(void);
extern int func_129460(void);
extern int func_0D2360(void);
extern void func_129688(void);
extern int func_1293E8(void);
extern void func_1296E0(int value);
extern void func_12BDB0(int *p, int a1);

void func_0C2AF0(int *o)
{
    if (D_001EFB32 == 0) {
        func_12BDB0(o, 0x1D);
        return;
    }
    if (func_1292C8(1) != 0) {
        func_0D1850(0, (const char *)(func_128B80(0x1AA2)), 0, 0);
        func_0D1888(4);
        return;
    }
    if (func_129378() == 0) {
        if (func_129EB8() != 0) {
            D_001EFAD0 = 0;
            func_129460();
            func_0D2360();
        }
        func_12BDB0(o, 0x1F);
    } else {
        func_129688();
        func_1293E8();
        func_12BDB0(o, 0x11);
        return;
    }
    func_1296E0(1);
}
