/* LEVEL_16:0x128660 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_001BD52C;
extern int D_001BD530;
extern struct GDE_Sound *func_106E98(unsigned int value);

void func_128660(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x4172c8a9u);
        D_001BD52C = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_106E98(0x58482e4eu);
        D_001BD530 = (int)resolved_sound;
    }
}
