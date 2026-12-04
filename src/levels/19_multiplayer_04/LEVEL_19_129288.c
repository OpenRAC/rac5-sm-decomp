/* LEVEL_19:0x129288 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BE6AC;
extern struct WAD_FILE_SOUND_BLOCK *D_001BE6B0;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_129288(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x4172c8a9u);
        D_001BE6AC = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x58482e4eu);
        D_001BE6B0 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
