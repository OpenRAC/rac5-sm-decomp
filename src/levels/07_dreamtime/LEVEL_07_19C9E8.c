/* LEVEL_07:0x19C9E8 -- stores the lookup result for the packed key in a global. */
extern int D_0021D07C;
extern struct GDE_Sound *func_12D068(unsigned int);

void func_19C9E8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x78E0611Fu);
        D_0021D07C = (int)resolved_sound;
    }
}
