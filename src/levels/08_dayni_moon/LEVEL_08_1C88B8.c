/* LEVEL_08:0x1C88B8 -- placement copy of LEVEL_04_1A39F8.c: stores the lookup result for the packed key in a global. */
extern int D_00252034;
extern struct GDE_Sound *func_13B5A0(unsigned int);

void func_1C88B8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0xEF5C8277u);
        D_00252034 = (int)resolved_sound;
    }
}
