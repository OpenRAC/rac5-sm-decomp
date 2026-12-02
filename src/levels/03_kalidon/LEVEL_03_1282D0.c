typedef struct WadFileHeader WadFileHeader;
typedef struct GDE_Sound GDE_Sound;
typedef WadFileHeader *(*WadFindCallback)(int *, unsigned int, int, int);

extern WadFileHeader *func_128770(int *location, unsigned int signature,
                                int asset_type, int wad_location);
extern GDE_Sound *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int signature, WadFindCallback find);

GDE_Sound *func_1282D0(unsigned int signature)
{
    return SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
        signature, func_128770);
}
