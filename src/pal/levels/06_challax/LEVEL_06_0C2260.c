/* RAC5 role
 * Symbol: func_0C2260
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_1292C8 checks for a busy card. D_001EFAB0 selects the alternate route
 *   after func_0D1358 returns one.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C2FD8
 */
extern unsigned char D_001EFAB0;
extern int D_001EFB14;

extern int func_1292C8(int a);
extern int func_1294B0(int a);
extern void func_12BD98(void *o, int state);
extern void func_12BDB0(void *o, int state);
extern int func_128B80(int id);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);
extern int func_0D1358(void);
extern int func_0D1368(void);
extern void func_0D1630(int a);

void func_0C2260(void *o)
{
    int a;
    int b;

    if (func_1292C8(1)) {
        func_12BD98(o, 0x1C);
        return;
    }
    if (func_1294B0(0)) {
        func_12BDB0(o, 0x1D);
        return;
    }
    a = func_128B80(0x1AA1);
    b = func_128B80(0x164B);
    func_0D1850(1, (const char *)a, (const char *)b, 0);
    func_0D1888(0xA);
    a = func_0D1358();
    if (func_0D1368() != 0) {
        switch (a) {
        case 1:
            func_0D1630(0);
            if (D_001EFAB0 != 0) {
                D_001EFB14 = 0x1A;
                func_12BDB0(o, 0x13);
            } else {
                func_12BDB0(o, 0x1E);
            }
            break;
        case 2:
            func_0D1630(0);
            func_12BDB0(o, 0x1E);
            break;
        }
    }
}
