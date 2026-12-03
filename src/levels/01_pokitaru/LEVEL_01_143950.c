/* LEVEL_01:0x143950 -- looks up the handles of two fixed keys and keeps them in globals. */
extern int D_002071D4;
extern int D_002071D8;
extern struct GDE_Sound *func_12A068(unsigned int value);

void func_143950(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x4172c8a9u);
        D_002071D4 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_12A068(0x58482e4eu);
        D_002071D8 = (int)resolved_sound;
    }
}
