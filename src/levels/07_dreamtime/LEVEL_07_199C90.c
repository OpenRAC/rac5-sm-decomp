/* LEVEL_07:0x199C90 -- stores the hash lookup result in a global. */
extern int D_0021CFE8;
extern struct GDE_Sound *func_12D068(unsigned int value);

void func_199C90(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x53940EB7u);
        D_0021CFE8 = (int)resolved_sound;
    }
}
