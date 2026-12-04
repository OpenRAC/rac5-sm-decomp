/* LEVEL_08:0x160518 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_002504C4;
extern struct GDE_Sound *func_13B5A0(unsigned int);

void func_160518(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xB29AAD12u);
        D_002504C4 = (int)resolved_sound;
    }
}
