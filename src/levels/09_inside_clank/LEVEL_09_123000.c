typedef void *(*WadLookup)(int *, unsigned int, int, int);

extern void *func_1234A0(int *location, unsigned int signature, int type, int preference);
extern void *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(unsigned int id, WadLookup find);

int func_123000(unsigned int value)
{
    return (int)SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(value, func_1234A0);
}
