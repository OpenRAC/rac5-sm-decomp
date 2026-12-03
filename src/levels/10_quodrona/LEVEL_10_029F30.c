/* LEVEL_10:0x029F30 -- placement copy of LEVEL_01_02A158.c: polls the two pending confirmation requests and applies the chosen answer: accept resets the request and the screen state, decline of the first one only clears its flag bit. */

struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001FD498;
extern unsigned char D_001FD499;
extern struct Game *D_001FCFAC;
extern unsigned char D_001F841C;

extern int func_02A1C8(int a);
extern void func_02A288(void);
extern int func_130310(int id);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D7E98(void);
extern void func_028230(void);
extern int func_130BF0(void);
extern int func_019F28(int a, int b);

void func_029F30(void)
{
    int r;

    if (func_02A1C8(7) != 0) {
        func_02A288();
    }
    if (D_001FD498 != 0) {
        int a;
        int b;
        int c;

        a = func_130310(0x2F0);
        b = func_130310(0x30A);
        c = func_130310(0x219);
        func_0D8390(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D7E98();
        if (r == 1) {
            D_001FD498 = 0;
            func_028230();
            D_001FCFAC->w_1C64 = 0;
            func_130BF0();
            D_001F841C = 0;
            func_019F28(1, 1);
        } else if (r == 2) {
            D_001FCFAC->flags_1940 &= ~0x800;
            D_001FD498 = 0;
        }
    } else if (D_001FD499 != 0) {
        int a;
        int b;

        a = func_130310(0x2F2);
        b = func_130310(0x1B7);
        func_0D8390(1, (const char *)a, (const char *)b, 0);
        r = func_0D7E98();
        if (r == 1) {
            D_001FD499 = 0;
            func_028230();
            D_001FCFAC->w_1C64 = 0;
            func_130BF0();
            D_001F841C = 0;
            func_019F28(1, 1);
        }
    }
}
