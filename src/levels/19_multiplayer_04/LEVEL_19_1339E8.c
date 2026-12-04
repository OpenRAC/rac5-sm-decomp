/* LEVEL_19:0x1339E8 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BE7AC;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_1339E8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0xB29AAD12u);
        D_001BE7AC = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
