/* LEVEL_02:0x154910 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021C2AC;
extern GDE_Sound *func_130418(unsigned int signature);

void func_154910(void)
{
    D_0021C2AC = func_130418(0xB29AAD12u);
}
