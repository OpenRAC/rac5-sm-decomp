/* LEVEL_05:0x125CD8 -- placement copy of LEVEL_01_12A360.c: registers a sound signature fixup while the table has room. */
extern int D_001F5F10;
extern int D_0033D750[];
typedef struct WAD_FILE_HEADER WadFileHeader;
typedef struct WadLocationID WadLocationID;
typedef WadFileHeader *(*FindWadAsset)(WadLocationID *location, unsigned int signature, int asset_type, int preference);

extern WadFileHeader *func_125E80(WadLocationID *location, unsigned int signature, int asset_type, int preference);
extern unsigned int SND_FixupSoundSignatures__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int *table, void *context, FindWadAsset find_asset);

void func_125CD8(void *first, void *second)
{
    if (D_001F5F10 < 0x40) {
        unsigned int result =
            SND_FixupSoundSignatures__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
                first, second, func_125E80);
        if (result != 0) {
            D_0033D750[D_001F5F10] = (int)result;
            D_001F5F10++;
        }
    }
}
