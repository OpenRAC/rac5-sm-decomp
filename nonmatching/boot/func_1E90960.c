/* USA boot reconstruction. The pinned GNU route links all 164 body bytes exactly. Review the two
   data words equal to an interior address before assigning the owner interval. */
/* Reset loaded flags on each asset chain and clear sound timestamps. */
typedef struct {
    unsigned char header[0x80];
    int loaded;
} WAD_FILE_HEADER;

typedef struct {
    unsigned char header[0xC0];
    unsigned int sound_timestamps[1];
} WAD_SoundTable;

typedef struct {
    unsigned int header;
    WAD_FILE_HEADER *assets[12];
} WAD_HEADER;

extern WAD_FILE_HEADER *WAD_NextAssetByType__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *asset);
extern WAD_SoundTable *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
    unsigned int signature, int type, WAD_HEADER *wad);
extern void SND_ResetSoundTimeStamps__FPUi(unsigned int *timestamps);

void func_1E90960(WAD_HEADER *wad) {
    unsigned int type;
    WAD_SoundTable *sounds;
    for (type = 0; type < 12; ++type) {
        WAD_FILE_HEADER *asset = wad->assets[type];
        while (asset != 0) {
            asset->loaded = 0;
            asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset);
        }
    }
    sounds = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(0xAABBCC9Fu, 4, wad);
    if (sounds != 0) {
        SND_ResetSoundTimeStamps__FPUi(sounds->sound_timestamps);
    }
}
