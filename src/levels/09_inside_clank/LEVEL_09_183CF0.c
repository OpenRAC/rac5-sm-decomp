/* LEVEL_09:0x183CF0 -- stores the lookup result for a fixed key in a global. */
extern int D_001F2554;
extern struct GDE_Sound *func_123000(unsigned int);

void func_183CF0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0x1DA9C3D0u);
        D_001F2554 = (int)resolved_sound;
    }
}
