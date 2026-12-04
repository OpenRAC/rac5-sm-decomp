/* LEVEL_10:0x1B0F10 -- placement copy of LEVEL_06_199CA0.c: looks up three named assets and caches their ids in the globals. */
extern struct GDE_Sound *func_127EC8(unsigned int value);
extern int D_00211A4C;
extern int D_00211A50;
extern int D_00211A54;

void func_1B0F10(void)
{
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0x9C1D9175u);
        D_00211A50 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xB3CE430Fu);
        D_00211A54 = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_127EC8(0xFDC0FC85u);
        D_00211A4C = (int)resolved_sound;
    }
}
