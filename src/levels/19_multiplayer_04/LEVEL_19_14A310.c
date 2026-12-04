/* LEVEL_19:0x14A310 -- placement copy of LEVEL_17_15E840.c: stores the lookup result for a fixed key in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BEB64;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_14A310(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x4DF20ABAu);
        D_001BEB64 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
