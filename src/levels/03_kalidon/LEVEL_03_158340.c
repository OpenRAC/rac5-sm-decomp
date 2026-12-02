/* LEVEL_03:0x158340 -- placement copy of LEVEL_01_159648.c: stores one hashed lookup result into two globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021FB14;
extern GDE_Sound *D_0021FB2C;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_158340(void)
{
    GDE_Sound *v = func_1282D0(0x56B82993u);

    D_0021FB14 = v;
    D_0021FB2C = v;
}
