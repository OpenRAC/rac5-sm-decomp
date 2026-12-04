/* LEVEL_09:0x18F910 -- placement copy of LEVEL_09_184880.c: looks up the handle of a fixed key and keeps it in a global. */
extern int D_001F2794;
extern struct GDE_Sound *func_123000(unsigned int value);

void func_18F910(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0x5de87f0eu);
        D_001F2794 = (int)resolved_sound;
    }
}
