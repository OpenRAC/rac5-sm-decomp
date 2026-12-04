/* Lvl05Portal class initialization in USA LEVEL_05.REL, 0x18A990..0x18AA44.
 * Cache three resource indices and initialize two fields of the sound block
 * when its signature lookup succeeds. The class record is unused.
 * Pinned GNU EE and SN link at the reviewed placement: 180 bytes, exact.
 * Reopen integration with the pointer-result sound wrappers and their
 * source-role controls reconciled.
 */

typedef struct {
    char pad00[0x1C];
    unsigned int key_1c;
    char pad20[0x70];
    unsigned int key_90;
} AssetKeys;

struct WAD_FILE_SOUND_BLOCK {
    unsigned int signature;
    char reserved_04[0xC];
    unsigned int flags;
    float value_14;
    float value_18;
    float value_1c;
    float value_20;
    int cleared_24;
};

extern AssetKeys D_00283C80;
extern int D_001F7824;
extern int D_001F785C;
extern int D_001F7894;
extern struct WAD_FILE_SOUND_BLOCK *D_001F78CC;

extern int func_106E40(unsigned int flags);
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_18A990(void *class_record)
{
    AssetKeys *keys = &D_00283C80;
    const unsigned int flags = 0xA0003041U;
    struct WAD_FILE_SOUND_BLOCK *config;

    D_001F7824 = func_106E40((keys->key_90 << 16) | flags);
    D_001F785C = func_106E40((keys->key_90 << 16) | 0xA00030C1U);
    D_001F7894 = func_106E40((keys->key_1c << 16) | flags);
    config = ((struct WAD_FILE_SOUND_BLOCK *)func_1259E0(0x55AE8E0FU));
    D_001F78CC = config;
    if (config != 0) {
        config->value_18 = 45.0f;
        config->value_1c = 45.0f;
    }
}
