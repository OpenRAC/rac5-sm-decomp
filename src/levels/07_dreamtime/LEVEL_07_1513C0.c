/* LEVEL_07:0x1513C0 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_0021B5E4;
extern struct GDE_Sound *func_12D068(unsigned int);

void func_1513C0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0xB29AAD12u);
        D_0021B5E4 = (int)resolved_sound;
    }
}
