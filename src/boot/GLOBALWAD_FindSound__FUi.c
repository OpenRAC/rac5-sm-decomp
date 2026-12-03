typedef void *(*WadLookup)(int *, unsigned int, int, int);
extern void *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(unsigned int id, WadLookup find);
extern void *GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID(int *location, unsigned int signature, int kind, int preference);

int GLOBALWAD_FindSound__FUi(unsigned int id) {
    return (int)SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
        id, GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID);
}
