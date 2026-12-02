/* LEVEL_19:0x16F218 -- placement copy of LEVEL_16_16E360.c: looks up the handle of a fixed key and keeps it in a global. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF424;
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);

void func_16F218(void)
{
    D_001BF424 = func_107538(0x90161bffu);
}
