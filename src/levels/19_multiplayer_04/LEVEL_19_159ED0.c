/* LEVEL_19:0x159ED0 -- patches the id bits of a global word and stores two hash lookups. */
extern unsigned int D_0024E3DC;
extern unsigned int D_001BEFDC;
extern struct WAD_FILE_SOUND_BLOCK *D_001BEFE0;
extern struct WAD_FILE_SOUND_BLOCK *D_001BEFE4;
extern struct WAD_FILE_SOUND_BLOCK *func_107538(unsigned int signature);

void func_159ED0(void)
{
    D_001BEFDC = (D_001BEFDC & 0xF800FFFF) | (D_0024E3DC << 16);
    D_001BEFE0 = func_107538(0xB57E0A29);
    D_001BEFE4 = func_107538(0xE7C5F2E2);
}
