typedef struct GDE_Sound GDE_Sound;

typedef void *(*WadLookup)(int *, unsigned int, int, int);

extern void *func_120B60(int *location, unsigned int signature, int type, int preference);
extern void *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(unsigned int id, WadLookup find);

GDE_Sound *func_1206C0(unsigned int signature)
{
    return SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(signature, func_120B60);
}
