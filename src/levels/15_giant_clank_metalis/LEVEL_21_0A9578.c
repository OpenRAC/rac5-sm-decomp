/* LEVEL_21:0x0A9578 -- placement copy of LEVEL_01_0C8F30.c: menu step: the first answer starts a message sequence, the second picks one of two confirm sequences depending on a global flag, otherwise a plain refresh runs on the object. */
extern unsigned char D_00155830;

extern int func_0F1AC0(int arg);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0F1B40(void);
extern int func_0F1BE0(void);
extern void func_0F1E80(void);
extern void func_0F45A8(int *p, int a1);
extern int func_0B7A80(int key, int state, int arg);
extern void func_0F1ED8(int value);
extern void func_0F45D8(char *record);

void func_0A9578(int *o)
{
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0xA57)), 0, 0);
        func_0B75C8(5);
    } else if (func_0F1B40() != 0) {
        if (D_00155830 != 0) {
            func_0F1BE0();
            func_0F1E80();
            func_0F45A8(o, 0x15);
        } else {
            func_0B7A80(2, 0xA58, 0x21A);
            func_0F1BE0();
            func_0F1E80();
            func_0F1ED8(1);
            func_0F45D8((char *)o);
        }
    } else {
        func_0F1ED8(1);
        func_0F45A8(o, 0x1D);
    }
}
