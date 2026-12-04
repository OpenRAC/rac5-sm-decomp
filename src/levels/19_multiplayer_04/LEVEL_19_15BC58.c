/* MP04CowCrate class initialization in USA LEVEL_19.REL, 0x15BC58..0x15BCA8.
 * The class loader supplies a class record. This callback caches three sound
 * blocks by signature for the class's positional sound calls.
 * Pinned GNU EE and SN link at the reviewed placement: 80 bytes, exact.
 * Reopen integration after reconciling the sound-block lookup's pointer
 * result with its accepted wrapper and callers.
 */
extern struct GDE_Sound *func_107538(unsigned int signature);

extern struct WAD_FILE_SOUND_BLOCK *D_001BEFF4;
extern struct WAD_FILE_SOUND_BLOCK *D_001BEFF8;
extern struct WAD_FILE_SOUND_BLOCK *D_001BEFFC;

void func_15BC58(void *class_record)
{
    {
        struct GDE_Sound *resolved_sound = func_107538(0x76106E4Fu);
        D_001BEFF4 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0x64CFECAFu);
        D_001BEFF8 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_107538(0xECC5ED73u);
        D_001BEFFC = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
}
