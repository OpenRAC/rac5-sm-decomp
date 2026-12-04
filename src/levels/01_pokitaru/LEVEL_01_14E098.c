/* LEVEL_01:0x14E098 -- stores the handle returned by the keyed lookup in the global. */
extern int D_002072DC;
extern struct GDE_Sound *func_12A068(unsigned int);

void func_14E098(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0xB29AAD12u);
        D_002072DC = (int)resolved_sound;
    }
}
