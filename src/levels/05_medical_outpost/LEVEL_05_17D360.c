/* LEVEL_05:0x17D360 -- stores the result of the lookup for a fixed id in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F768C;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_17D360(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xABF0EDA8u);
        D_001F768C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
