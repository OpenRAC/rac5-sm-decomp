/* LEVEL_23:0x150F48 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_001DAB04;
extern struct GDE_Sound *func_11AEE0(unsigned int);

void func_150F48(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11AEE0(0xB29AAD12u);
        D_001DAB04 = (int)resolved_sound;
    }
}
