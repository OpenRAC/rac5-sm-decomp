/* RAC5 role
 * Symbol: func_0C3968
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_1292C8 keeps 0x1AB4 visible. When func_129348 signals failure,
 *   D_001EFAB0 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C46E0
 */
extern unsigned char D_001EFAB0;
extern int func_1292C8(int a0);
extern int func_128B80(int a0);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a0);
extern int func_129348(void);
extern int func_1293E8(void);
extern void func_129688(void);
extern void func_1296E0(int value);
extern void func_12BDB0(int *p, int a1);
extern void func_12BDE0(char *record);
extern int func_0D1D40(int key, int state, int arg);

void func_0C3968(char *obj)
{
    if (func_1292C8(1) != 0) {
        func_0D1850(0, (const char *)(func_128B80(0x1AB4)), 0, 0);
        func_0D1888(4);
        return;
    }
    if (func_129348() != 0) {
        if (D_001EFAB0 != 0) {
            func_1293E8();
            func_129688();
            func_12BDB0((int *)obj, 0x14);
        } else {
            func_0D1D40(2, 0x1AB7, 0x164B);
            func_1293E8();
            func_129688();
            func_1296E0(1);
            func_12BDE0(obj);
        }
    } else {
        func_12BDB0((int *)obj, 8);
    }
}
