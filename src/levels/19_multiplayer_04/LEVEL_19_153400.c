/* LEVEL_19:0x153400 -- placement copy of LEVEL_16_159060.c: stores the results of two hashed lookups in globals (the first key mixes in a global id). */
extern int D_0024E4D8;
extern struct WAD_FILE_SOUND_BLOCK *D_001BEE3C;
extern void func_0D46E8(unsigned int value);
extern struct GDE_Sound *func_107538(unsigned int signature);
extern int D_002E53B0;

void func_153400(void)
{
    int *p = &D_002E53B0;

    *p = ((int (*)(unsigned int))func_0D46E8)(((unsigned int)D_0024E4D8 << 16) | 0x80007041u);
    {
        struct GDE_Sound *resolved_sound = func_107538(0xB51D9411u);
        D_001BEE3C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
