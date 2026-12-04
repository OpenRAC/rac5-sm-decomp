/* LEVEL_10:0x14CBA0 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_0020FF54;
extern struct GDE_Sound *func_127EC8(unsigned int);

void func_14CBA0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xB29AAD12u);
        D_0020FF54 = (int)resolved_sound;
    }
}
