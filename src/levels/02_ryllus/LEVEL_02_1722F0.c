/* LEVEL_02:0x1722F0 -- placement copy of LEVEL_01_159648.c: stores one hashed lookup result into two globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021C5D4;
extern GDE_Sound *D_0021C5EC;
extern GDE_Sound *func_130418(unsigned int signature);

void func_1722F0(void)
{
    GDE_Sound *v = func_130418(0x56B82993u);

    D_0021C5D4 = v;
    D_0021C5EC = v;
}
