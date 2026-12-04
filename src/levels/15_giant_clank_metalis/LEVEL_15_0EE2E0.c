/* USA LEVEL_15/LEVEL_21:0x0EE2E0 (76 bytes), LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE.
 * Placement adaptation of the accepted frontend LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE.c.
 */
extern int D_0015B80C;
extern int func_0EDCF8(unsigned int signature, int type, int arg);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

void func_0EE2E0(unsigned int signature, int type)
{
    if (!func_0EDCF8(signature, type, D_0015B80C)) {
        GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
    }
}
