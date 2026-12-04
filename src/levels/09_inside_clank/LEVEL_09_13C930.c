/* LEVEL_09:0x13C930 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_001F0CD4;
extern int D_001F0CD8;
extern struct GDE_Sound *func_123000(unsigned int value);

void func_13C930(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0x4172c8a9u);
        D_001F0CD4 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_123000(0x58482e4eu);
        D_001F0CD8 = (int)resolved_sound;
    }
}
