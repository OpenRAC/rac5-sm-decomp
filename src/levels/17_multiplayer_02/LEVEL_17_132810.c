/* LEVEL_17:0x132810 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_001B0C24;
extern struct GDE_Sound *func_106410(unsigned int);

void func_132810(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0xB29AAD12u);
        D_001B0C24 = (int)resolved_sound;
    }
}
