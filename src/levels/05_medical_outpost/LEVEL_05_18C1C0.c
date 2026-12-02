/* LEVEL_05:0x18C1C0 -- stores the hashed id of the entry name in the global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F78DC;
extern struct WAD_FILE_SOUND_BLOCK *func_1259E0(unsigned int signature);

void func_18C1C0(void)
{
    D_001F78DC = func_1259E0(0xDE02EC89u);
}
