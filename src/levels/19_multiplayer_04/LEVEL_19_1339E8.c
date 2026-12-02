/* LEVEL_19:0x1339E8 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BE7AC;
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);

void func_1339E8(void)
{
    D_001BE7AC = func_107538(0xB29AAD12u);
}
