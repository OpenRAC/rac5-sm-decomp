typedef struct GDE_Sound GDE_Sound;
typedef struct WAD_FILE_HEADER WAD_FILE_HEADER;

typedef WAD_FILE_HEADER *(*FindAsset)(int *location_out, unsigned int hash, int type, int location);

extern WAD_FILE_HEADER *func_105FE8(int *location_out, unsigned int hash, int type, int location);
extern GDE_Sound *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int hash, FindAsset find);

GDE_Sound *func_105B48(unsigned int hash)
{
    return SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(hash, func_105FE8);
}
