/* LEVEL_19:0x159840 -- looks up a fixed id and stores the handle in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BEFD0;
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);

void func_159840(void)
{
    D_001BEFD0 = func_107538(0x497916FBu);
}
