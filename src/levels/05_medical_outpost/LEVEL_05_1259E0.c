struct WAD_FILE_SOUND_BLOCK;

typedef void *(*WadLookup)(int *, unsigned int, int, int);

extern void *func_125E80(int *location, unsigned int signature, int type, int preference);
extern void *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(unsigned int id, WadLookup find);

struct WAD_FILE_SOUND_BLOCK *func_1259E0(unsigned int value)
{
    return SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(value, func_125E80);
}
