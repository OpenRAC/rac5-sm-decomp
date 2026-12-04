/* LEVEL_05:0x17C398 -- stores the result of a hash lookup in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F764C;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_17C398(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xEE124B99u);
        D_001F764C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
