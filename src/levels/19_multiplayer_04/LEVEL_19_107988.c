/* USA LEVEL_19.REL copy of the accepted boot source src/boot/LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE.c (boot 0x01E8DD20),
   placed at 0x107988..+76. Calls and data use this module's local addresses;
   the comments below describe the boot original. */
extern void *D_001B5B1C;
extern void *func_1073A0(
    unsigned int signature, int type, void *header);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(
    unsigned int signature, int type);

void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature,
                                                        int type) {
    void *asset = func_1073A0(
        signature, type, D_001B5B1C);
    if (asset != 0) {
        return asset;
    }
    return GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
}
