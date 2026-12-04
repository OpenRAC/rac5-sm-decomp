/* LEVEL_24:0x139770 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_001D8174;
extern int D_001D8178;
extern struct GDE_Sound *func_11FB68(unsigned int value);

void func_139770(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x4172c8a9u);
        D_001D8174 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x58482e4eu);
        D_001D8178 = (int)resolved_sound;
    }
}
