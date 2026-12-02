/* LEVEL_03:0x14D528 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021F97C;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_14D528(void)
{
    D_0021F97C = func_1282D0(0xB29AAD12u);
}
