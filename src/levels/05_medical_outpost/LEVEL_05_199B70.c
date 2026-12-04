/* LEVEL_05:0x199B70 -- looks up the handles of two fixed keys and keeps them in globals. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F7BB4;
extern struct WAD_FILE_SOUND_BLOCK *D_001F7BB8;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_199B70(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x84DE7FF4u);
        D_001F7BB4 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xE6E5E245u);
        D_001F7BB8 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
