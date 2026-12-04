/* LEVEL_19:0x152170 -- placement copy of LEVEL_06_16EE18.c: resets slot 0 and stores the handle returned for a fixed hash into a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BEE1C;
extern void func_0D9168(int index);
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_152170(void)
{
    func_0D9168(0);
    {
        struct GDE_Sound *resolved_sound = func_107538(0xE5BB22E4u);
        D_001BEE1C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
