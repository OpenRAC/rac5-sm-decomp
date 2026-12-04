/* LEVEL_06:0x144790 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_001F5EDC;
extern struct GDE_Sound *func_1206C0(unsigned int);

void func_144790(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xB29AAD12u);
        D_001F5EDC = (int)resolved_sound;
    }
}
