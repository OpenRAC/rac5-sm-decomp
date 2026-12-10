/* USA LEVEL_04.REL copy of the accepted boot source src/boot/LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE.c (boot 0x01E8DD20),
   placed at 0x136938..+76. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
extern void *D_002202AC;
extern void *func_1362F8(
    unsigned int signature, int type, void *header);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(
    unsigned int signature, int type);

void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature,
                                                        int type) {
    void *asset = func_1362F8(
        signature, type, D_002202AC);
    if (asset != 0) {
        return asset;
    }
    return GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
}
