/* LEVEL_17:0x1367C8 -- placement copy of LEVEL_02_164D58.c: caches the ids of two named assets in globals. */
extern struct GDE_Sound *func_106410(unsigned int);
extern int D_001B0CFC;
extern int D_001B0D00;

void func_1367C8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_106410(0xB94F812Du);
        D_001B0CFC = (int)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_106410(0xD1709131u);
        D_001B0D00 = (int)resolved_sound;
    }
}
