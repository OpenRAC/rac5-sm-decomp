/* LEVEL_07:0x146C78 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_0021B4DC;
extern int D_0021B4E0;
extern struct GDE_Sound *func_12D068(unsigned int value);

void func_146C78(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x4172c8a9u);
        D_0021B4DC = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_12D068(0x58482e4eu);
        D_0021B4E0 = (int)resolved_sound;
    }
}
