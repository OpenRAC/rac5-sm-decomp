/* LEVEL_05:0x149A88 -- placement copy of LEVEL_01_14E098.c: stores the handle returned by the keyed lookup in the global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001F635C;
extern struct WAD_FILE_SOUND_BLOCK *func_1259E0(unsigned int signature);

void func_149A88(void)
{
    D_001F635C = func_1259E0(0xB29AAD12u);
}
