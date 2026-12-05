/* LEVEL_01:0x12A4B8. Looks up the current WAD first, then the global table. */
extern void *D_00206E8C;
extern void *func_129E78(unsigned int signature, int type, void *header);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

void *func_12A4B8(unsigned int signature, int type)
{
    void *result = func_129E78(signature, type, D_00206E8C);

    if (result == 0) {
        result = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
    }
    return result;
}
