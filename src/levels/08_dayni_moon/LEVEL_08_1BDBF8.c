/* LEVEL_08:0x1BDBF8 -- placement copy of LEVEL_04_19CEC8.c: stores the lookup result for a constant key in a global. */
extern int D_00251E34;
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_1BDBF8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x1110E251u);
        D_00251E34 = (int)resolved_sound;
    }
}
