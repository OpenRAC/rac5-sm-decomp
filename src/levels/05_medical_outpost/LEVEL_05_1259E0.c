typedef struct WAD_FILE_HEADER WadFileHeader;
typedef struct WadLocationID WadLocationID;
typedef WadFileHeader *(*FindWadAsset)(WadLocationID *location, unsigned int signature, int asset_type, int preference);

extern WadFileHeader *func_125E80(WadLocationID *location, unsigned int signature, int asset_type, int preference);
extern struct WAD_FILE_SOUND_BLOCK *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(unsigned int signature, FindWadAsset find_asset);

struct WAD_FILE_SOUND_BLOCK *func_1259E0(unsigned int value)
{
    return SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(value, func_125E80);
}
