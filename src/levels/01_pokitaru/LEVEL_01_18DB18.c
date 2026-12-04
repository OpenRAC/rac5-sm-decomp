/* LEVEL_01:0x18DB18 -- stores the lookup result for a fixed id in a global. */
extern int D_00208714;
extern struct GDE_Sound *func_12A068(unsigned int);

void func_18DB18(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x4681B921u);
        D_00208714 = (int)resolved_sound;
    }
}
