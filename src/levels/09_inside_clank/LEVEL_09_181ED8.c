/* LEVEL_09:0x181ED8 -- stores the lookup result for a fixed key in a global. */
extern int D_001F2524;
extern struct GDE_Sound *func_123000(unsigned int);

void func_181ED8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0x404D7B42u);
        D_001F2524 = (int)resolved_sound;
    }
}
