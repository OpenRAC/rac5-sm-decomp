/* LEVEL_19:0x137AC0 -- placement copy of LEVEL_01_159648.c: stores one hashed lookup result into two globals. */
extern int D_001BE884;
extern int D_001BE89C;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_137AC0(void)
{
    int v = (int)((struct WAD_FILE_SOUND_BLOCK *)func_107538(0x56B82993u));

    D_001BE884 = v;
    D_001BE89C = v;
}
