/* LEVEL_05:0x1A5E30 -- placement copy of LEVEL_01_1AB830.c: stores the result of func_1259E0 for a fixed key (0xDA845AEE) in a global, then calls func_15BAC8. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F7D94;
extern struct GDE_Sound *func_1259E0(unsigned int signature);
extern void func_15BAC8(void);

void func_1A5E30(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xDA845AEEu);
        D_001F7D94 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    func_15BAC8();
}
