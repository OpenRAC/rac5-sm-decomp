/* LEVEL_24:0x1445E8 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern int D_001D8284;
extern struct GDE_Sound *func_11FB68(unsigned int);

void func_1445E8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0xB29AAD12u);
        D_001D8284 = (int)resolved_sound;
    }
}
