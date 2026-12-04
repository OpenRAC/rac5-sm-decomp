/* LEVEL_03:0x082B58 -- placement copy of LEVEL_01_082CD8.c: latches a one-time sound lookup result into a global, then stores it through the second argument when a status check passes. */

typedef struct GDE_Sound GDE_Sound;

extern unsigned char D_0020E880;
extern GDE_Sound *D_0020E87C;

GDE_Sound *func_1282D0(unsigned int signature);
int func_0A2780(void);

void func_082B58(int a0, GDE_Sound **a1)
{
    if (D_0020E880 == 0) {
        D_0020E880 = 1;
        D_0020E87C = func_1282D0(0x26215A62);
    }
    if ((func_0A2780() & 7) == 1) {
        *a1 = D_0020E87C;
    }
}
