/* LEVEL_19:0x16F9C0 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF4D0;
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);

void func_16F9C0(void)
{
    D_001BF4D0 = func_107538(0x28c985a4u);
}
