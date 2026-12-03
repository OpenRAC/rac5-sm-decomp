/* LEVEL_19:0x16CC88 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF2D4;
extern struct GDE_Sound *func_107538(unsigned int signature);
extern void func_18D118(void);

void func_16CC88(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0xDA6F64B6u);
        D_001BF2D4 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    func_18D118();
}
