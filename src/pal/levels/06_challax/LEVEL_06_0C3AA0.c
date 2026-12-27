/* RAC5 role
 * Symbol: func_0C3AA0
 * Name: PollSaveDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the deletion warning until the card is ready. Select state 8 on
 *   success or route a failure to a retry or an error notice.
 * Evidence: Text 0x1AB8 identifies deletion. D_001EFAB0 selects retry state 22 or message
 *   0x1ABA with OK (0x164B) after func_129348 reports failure.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C4818
 */
extern unsigned char D_001EFAB0;
extern int func_1292C8(int a0);
extern int func_128B80(int a0);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a0);
extern int func_129348(void);
extern int func_1293E8(void);
extern void func_129688(void);
extern void func_1296E0(int a0);
extern int func_0D1D40(int key, int state, int arg);
extern void func_12BDB0(int *p, int a1);
extern void func_12BDE0(char *record);

void func_0C3AA0(int *o)
{
    if (func_1292C8(1) != 0) {
        func_0D1850(0, (const char *)(func_128B80(0x1AB8)), 0, 0);
        func_0D1888(4);
    } else if (func_129348() != 0) {
        if (D_001EFAB0 != 0) {
            func_1293E8();
            func_129688();
            func_12BDB0(o, 0x16);
        } else {
            func_0D1D40(2, 0x1ABA, 0x164B);
            func_1293E8();
            func_129688();
            func_1296E0(1);
            func_12BDE0((char *)o);
        }
    } else {
        func_12BDB0(o, 8);
    }
}
