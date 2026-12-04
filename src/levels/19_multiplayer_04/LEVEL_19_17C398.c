/* LEVEL_19:0x17C398 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF5F0;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_17C398(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x28c985a4u);
        D_001BF5F0 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
