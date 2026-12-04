/* LEVEL_16:0x132DC0 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_001BD62C;
extern struct GDE_Sound *func_106E98(unsigned int);

void func_132DC0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0xB29AAD12u);
        D_001BD62C = (int)resolved_sound;
    }
}
