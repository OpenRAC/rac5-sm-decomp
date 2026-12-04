/* LEVEL_05:0x18C1C0 -- stores the hashed id of the entry name in the global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F78DC;
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_18C1C0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xDE02EC89u);
        D_001F78DC = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
