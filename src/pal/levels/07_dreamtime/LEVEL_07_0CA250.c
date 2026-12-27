/* RAC5 role
 * Symbol: func_0CA250
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0CA1E0 sets D_00214F32. The busy path displays 0x1AA2 and func_135CA8
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CAFD8
 */
extern unsigned char D_00214F32;
extern unsigned char D_00214ED0;
extern int func_135BF8(int a);
extern int func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);
extern int func_135CA8(void);
extern int func_1367E8(void);
extern int func_135D90(void);
extern int func_0D9AC0(void);
extern void func_135FB8(void);
extern int func_135D18(void);
extern void func_136010(int value);
extern void func_1386E0(int *p, int a1);

void func_0CA250(int *o)
{
    if (D_00214F32 == 0) {
        func_1386E0(o, 0x1D);
        return;
    }
    if (func_135BF8(1) != 0) {
        func_0D8FB0(0, (const char *)(func_1354B0(0x1AA2)), 0, 0);
        func_0D8FE8(4);
        return;
    }
    if (func_135CA8() == 0) {
        if (func_1367E8() != 0) {
            D_00214ED0 = 0;
            func_135D90();
            func_0D9AC0();
        }
        func_1386E0(o, 0x1F);
    } else {
        func_135FB8();
        func_135D18();
        func_1386E0(o, 0x11);
        return;
    }
    func_136010(1);
}
