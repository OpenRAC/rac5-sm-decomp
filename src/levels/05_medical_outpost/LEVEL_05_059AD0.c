extern int D_001E3C24;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_059AD0(void)
{
    if (D_001E3C24 == 0)
        D_001E3C24 = (int)((struct WAD_FILE_SOUND_BLOCK *)func_1259E0((int)0xC81E4D83u));
}
