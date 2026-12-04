/* LEVEL_09:0x147078 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_001F0DDC;
extern struct GDE_Sound *func_123000(unsigned int);

void func_147078(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0xB29AAD12u);
        D_001F0DDC = (int)resolved_sound;
    }
}
