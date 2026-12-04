/* LEVEL_08:0x155DD0 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern int D_002503BC;
extern int D_002503C0;
extern struct GDE_Sound *func_13B5A0(unsigned int value);

void func_155DD0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x4172c8a9u);
        D_002503BC = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_13B5A0(0x58482e4eu);
        D_002503C0 = (int)resolved_sound;
    }
}
