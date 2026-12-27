/* RAC5 role
 * Symbol: func_018E78
 * Name: HandleLoadResult
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the loading warning while the card is busy. Restore the front end from
 *   the loaded state on success or return to state 30 after a load error.
 * Evidence: Text 0x1AB0 indicates loading. A nonzero func_020668 result posts 0x1AAF with
 *   OK (0x164B). Success passes the result of func_003568 to func_001B40.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019FF0
 */
extern unsigned char D_00027E50;
extern int func_0205B8(int a0);
extern int func_01F778(int a0);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a0);
extern int func_020668(void);
extern int func_0206D8(void);
extern void func_020988(void);
extern void func_0209E0(int value);
extern void func_0229A0(int *p, int a1);
extern void func_0229D0(int *p);
extern int func_015308(int key, int state, int arg);
extern void func_0037F8(void);
extern int func_020B40(int a, int unused);
extern int func_020750(void);
extern void func_0033F0(void);
extern int func_003568(void);
extern int func_001B40(int a, int b);

void func_018E78(char *obj)
{
    if (func_0205B8(1) != 0) {
        func_0140E0(0, (const char *)(func_01F778(0x1AB0)), 0, 0);
        func_014118(4);
        return;
    }
    if (func_020668() != 0) {
        func_015308(2, 0x1AAF, 0x164B);
        func_0206D8();
        func_020988();
        func_0229A0((int *)obj, 0x1E);
        func_0209E0(1);
    } else {
        func_0037F8();
        func_020B40(0, 1);
        D_00027E50 = 0;
        func_020750();
        func_0033F0();
        func_001B40(func_003568(), 0);
        func_0209E0(1);
        func_0229D0((int *)obj);
    }
}
