/* LEVEL_05:0x149A88 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F635C;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_149A88(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xB29AAD12u);
        D_001F635C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
