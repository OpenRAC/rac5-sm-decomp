/* RAC5 role
 * Symbol: func_0C1AB8
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0C1A48 sets D_001D18B2. The busy path displays 0x1AA2 and func_1287A8
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C27E0
 */
extern unsigned char D_001D18B2;
extern unsigned char D_001D1850;
extern int func_1286F8(int a);
extern int func_127FB0(int id);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);
extern int func_1287A8(void);
extern int func_1292E8(void);
extern int func_128890(void);
extern int func_0D13C8(void);
extern void func_128AB8(void);
extern int func_128818(void);
extern void func_128B10(int value);
extern void func_12B1E0(int *p, int a1);

void func_0C1AB8(int *o)
{
    if (D_001D18B2 == 0) {
        func_12B1E0(o, 0x1D);
        return;
    }
    if (func_1286F8(1) != 0) {
        func_0D08A8(0, (const char *)(func_127FB0(0x1AA2)), 0, 0);
        func_0D08E0(4);
        return;
    }
    if (func_1287A8() == 0) {
        if (func_1292E8() != 0) {
            D_001D1850 = 0;
            func_128890();
            func_0D13C8();
        }
        func_12B1E0(o, 0x1F);
    } else {
        func_128AB8();
        func_128818();
        func_12B1E0(o, 0x11);
        return;
    }
    func_128B10(1);
}
