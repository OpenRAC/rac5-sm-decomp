/* LEVEL_19:0x15C570 -- stores three hash lookups into globals and merges a global field into bits 16-26 of a flags word. */
extern unsigned int D_001BF004;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF008;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF00C;
extern struct WAD_FILE_SOUND_BLOCK *D_001BF010;
extern int D_0024E46C;
extern struct GDE_Sound *func_107538(unsigned int signature);

void func_15C570(void)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0xE8FFDF58u);
        D_001BF008 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x729616D7u);
        D_001BF010 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x845D986Cu);
        D_001BF00C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    D_001BF004 = (D_001BF004 & 0xF800FFFFu) | (D_0024E46C << 16);
}
