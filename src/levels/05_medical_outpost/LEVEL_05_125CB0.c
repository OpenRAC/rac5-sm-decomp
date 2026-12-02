typedef struct WAD_FILE_HEADER WadFileHeader;
typedef struct WadLocationID WadLocationID;
typedef WadFileHeader *(*FindWadAsset)(WadLocationID *location, unsigned int signature, int asset_type, int preference);

extern WadFileHeader *func_125E80(WadLocationID *location, unsigned int signature, int asset_type, int preference);
extern int SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb(unsigned int *table, void *context, FindWadAsset find_asset, int flag);

void func_125CB0(unsigned int *table, void *context)
{
    SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb(table, context, func_125E80, 0);
}
