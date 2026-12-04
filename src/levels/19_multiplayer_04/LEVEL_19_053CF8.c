extern int D_001A3544;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_053CF8(void)
{
    if (D_001A3544 == 0)
        D_001A3544 = (int)((struct WAD_FILE_SOUND_BLOCK *)func_107538((int)0xC81E4D83u));
}
