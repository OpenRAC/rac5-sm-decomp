/* FRONTEND:0x01F038 -- when the first helper finds nothing, looks the signature up in the global wad. */
extern void *D_000326E4;
extern void *func_01EF10(unsigned int signature, int type, void *header);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type)
{
    void *result = func_01EF10(signature, type, D_000326E4);
    if (result == 0)
        return GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
    return result;
}
