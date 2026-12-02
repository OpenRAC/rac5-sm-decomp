/* LEVEL_03:0x142DE0 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021F874;
extern GDE_Sound *D_0021F878;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_142DE0(void)
{
    D_0021F874 = func_1282D0(0x4172c8a9u);
    D_0021F878 = func_1282D0(0x58482e4eu);
}
