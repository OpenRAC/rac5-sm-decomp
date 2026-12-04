/* LEVEL_19:0x16F218 -- placement copy of LEVEL_16_16E360.c: looks up the handle of a fixed key and keeps it in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF424;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_16F218(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x90161bffu);
        D_001BF424 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
