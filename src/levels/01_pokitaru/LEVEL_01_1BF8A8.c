/* LEVEL_01:0x1BF8A8 -- stores the result of a hashed lookup in a global. */
extern int D_00208E8C;
extern struct GDE_Sound *func_12A068(unsigned int);

void func_1BF8A8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0xFC17ADFFu);
        D_00208E8C = (int)resolved_sound;
    }
}
