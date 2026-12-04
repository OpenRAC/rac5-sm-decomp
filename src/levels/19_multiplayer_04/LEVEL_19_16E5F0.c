/* LEVEL_19:0x16E5F0 -- placement copy of LEVEL_16_16D738.c: caches the keyed lookup 0x90161BFF in a global and then runs the follow-up step. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF37C;
extern struct GDE_Sound *func_107538(unsigned int signature);
extern void func_18D118(void);

void func_16E5F0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x90161BFFu);
        D_001BF37C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    func_18D118();
}
