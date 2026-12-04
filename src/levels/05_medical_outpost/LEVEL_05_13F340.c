/* LEVEL_05:0x13F340 -- placement copy of LEVEL_01_143950.c: looks up the handles of two fixed keys and keeps them in globals. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F6254;
extern struct WAD_FILE_SOUND_BLOCK *D_001F6258;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_13F340(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x4172c8a9u);
        D_001F6254 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x58482e4eu);
        D_001F6258 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
