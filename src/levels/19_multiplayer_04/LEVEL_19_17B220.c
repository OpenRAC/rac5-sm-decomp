/* LEVEL_19:0x17B220 -- placement copy of LEVEL_06_1B1E98.c: resets the first slot and caches two hashed handles in globals. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF5D4;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF5D8;
extern void func_0D9168(int index);
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_17B220(void)
{
    func_0D9168(0);
    {
        struct GDE_Sound *resolved_sound = func_107538(0x4E5D6E69U);
        D_001BF5D4 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0xB3CE430FU);
        D_001BF5D8 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
