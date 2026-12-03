/* LEVEL_10:0x140D50 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_0020FE34;
extern int D_0020FE38;
extern struct GDE_Sound *func_127EC8(unsigned int value);

void func_140D50(void)
{
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0x4172c8a9u);
        D_0020FE34 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0x58482e4eu);
        D_0020FE38 = (int)resolved_sound;
    }
}
