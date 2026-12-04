/* LEVEL_06:0x188008 -- stores the result of a hashed lookup in a global. */
extern int D_001F7774;
extern struct GDE_Sound *func_1206C0(unsigned int);

void func_188008(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1206C0(0xE5BB22E4u);
        D_001F7774 = (int)resolved_sound;
    }
}
