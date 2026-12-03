/* LEVEL_04:0x17F590 -- placement copy of LEVEL_01_172098.c: stores the result of a hash lookup in a global. */
extern int D_002210BC;
extern struct GDE_Sound *func_1364E8(unsigned int value);

void func_17F590(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xE5894BADu);
        D_002210BC = (int)resolved_sound;
    }
}
