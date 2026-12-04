/* LEVEL_03:0x1960C8 -- looks up the id kept in one global and stores the result in the next global. */
typedef struct GDE_Sound GDE_Sound;

extern unsigned int D_002214E8;
extern GDE_Sound *D_002214EC;
extern GDE_Sound *func_1282D0(unsigned int signature);

void func_1960C8(void)
{
    D_002214EC = func_1282D0(D_002214E8);
}
