/* LEVEL_02:0x14A1C8 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021C1A4;
extern GDE_Sound *D_0021C1A8;
extern GDE_Sound *func_130418(unsigned int signature);

void func_14A1C8(void)
{
    D_0021C1A4 = func_130418(0x4172c8a9u);
    D_0021C1A8 = func_130418(0x58482e4eu);
}
