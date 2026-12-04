/* LEVEL_04:0x1D2768 -- placement copy of LEVEL_01_1BF8A8.c: stores the result of a hashed lookup in a global. */
extern int D_002226E4;
extern struct GDE_Sound *func_1364E8(unsigned int);

void func_1D2768(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xFC17ADFFu);
        D_002226E4 = (int)resolved_sound;
    }
}
