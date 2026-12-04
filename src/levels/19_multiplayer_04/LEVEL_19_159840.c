/* LEVEL_19:0x159840 -- looks up a fixed id and stores the handle in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BEFD0;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_159840(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x497916FBu);
        D_001BEFD0 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
