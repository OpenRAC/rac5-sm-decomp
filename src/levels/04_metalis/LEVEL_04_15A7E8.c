/* LEVEL_04:0x15A7E8 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_00220A1C;
extern struct GDE_Sound *func_1364E8(unsigned int);

void func_15A7E8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xB29AAD12u);
        D_00220A1C = (int)resolved_sound;
    }
}
