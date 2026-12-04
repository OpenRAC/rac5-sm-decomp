/* LEVEL_19:0x166DC0 -- placement copy of LEVEL_17_15E840.c: stores the lookup result for a fixed key in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF234;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_166DC0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x4DF20ABAu);
        D_001BF234 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
