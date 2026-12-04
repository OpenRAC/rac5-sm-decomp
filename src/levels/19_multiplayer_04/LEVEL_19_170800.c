/* LEVEL_19:0x170800 -- placement copy of LEVEL_01_1AB830.c: stores the result of func_107538 for a fixed key (0xDA845AEE) in a global, then calls func_1420A0. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF4DC;
extern struct GDE_Sound *func_107538(unsigned int signature);
extern void func_1420A0(void);

void func_170800(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0xDA845AEEu);
        D_001BF4DC = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    func_1420A0();
}
