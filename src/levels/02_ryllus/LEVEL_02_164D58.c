/* LEVEL_02:0x164D58 -- caches the ids of two named assets in globals. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *func_130418(unsigned int signature);
extern GDE_Sound *D_0021C4CC;
extern GDE_Sound *D_0021C4D0;

void func_164D58(void)
{
    D_0021C4CC = func_130418(0xB94F812Du);
    D_0021C4D0 = func_130418(0xD1709131u);
}
