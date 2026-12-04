/* LEVEL_19:0x16F9C0 -- placement copy of LEVEL_06_1B3740.c: stores the handle looked up for one fixed key. */
extern struct WAD_FILE_SOUND_BLOCK *D_001BF4D0;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_16F9C0(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x28c985a4u);
        D_001BF4D0 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
