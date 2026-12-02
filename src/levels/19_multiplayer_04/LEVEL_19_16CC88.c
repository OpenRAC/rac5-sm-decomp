/* LEVEL_19:0x16CC88 -- placement copy of LEVEL_01_19C8C8.c: caches the keyed lookup 0xDA6F64B6 in a global and then loads the resource set. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF2D4;
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);
extern void func_18D118(void);

void func_16CC88(void)
{
    D_001BF2D4 = func_107538(0xDA6F64B6u);
    func_18D118();
}
