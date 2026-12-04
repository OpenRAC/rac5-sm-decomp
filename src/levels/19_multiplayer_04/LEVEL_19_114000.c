extern struct WAD_FILE_SOUND_BLOCK *D_001B949C;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_114000(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x97A6D9B1u);
        D_001B949C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
