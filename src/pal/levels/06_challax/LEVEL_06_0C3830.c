/* RAC5 role
 * Symbol: func_0C3830
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_001EFAB0 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C45A8
 */
extern unsigned char D_001EFAB0;

extern int func_1292C8(int arg);
extern int func_128B80(int id);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);
extern int func_129348(void);
extern int func_1293E8(void);
extern void func_129688(void);
extern void func_12BDB0(int *p, int a1);
extern int func_0D1D40(int key, int state, int arg);
extern void func_1296E0(int value);
extern void func_12BDE0(char *record);

void func_0C3830(int *o)
{
    if (func_1292C8(1) != 0) {
        func_0D1850(0, (const char *)(func_128B80(0x1A9C)), 0, 0);
        func_0D1888(4);
    } else if (func_129348() != 0) {
        if (D_001EFAB0 != 0) {
            func_1293E8();
            func_129688();
            func_12BDB0(o, 0x15);
        } else {
            func_0D1D40(2, 0x1A9D, 0x164B);
            func_1293E8();
            func_129688();
            func_1296E0(1);
            func_12BDE0((char *)o);
        }
    } else {
        func_1296E0(1);
        func_12BDB0(o, 0x1D);
    }
}
