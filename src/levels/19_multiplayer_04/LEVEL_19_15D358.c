/* LEVEL_19:0x15D358 -- stores the lookup results for two fixed ids in two globals. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF020;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF024;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_15D358(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0xDB6136C6u);
        D_001BF024 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x92377558u);
        D_001BF020 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
