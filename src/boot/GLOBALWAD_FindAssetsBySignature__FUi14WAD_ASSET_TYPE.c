/* Search the transition WAD, the loaded player WAD, and the global WAD in that order. */
typedef struct {
    char pad0[0x38];
    unsigned int loaded38;
    char pad3C[0xC];
    void *header48;
    char pad4C[8];
    void *header54;
    char pad58[8];
    void *header60;
} GLOBAL_WAD;

extern GLOBAL_WAD global_wad;
extern void *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
    unsigned int signature, int type, void *header);

void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature,
                                                           int type) {
    void *asset;

    asset = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(signature, type, global_wad.header54);
    if (asset != 0)
        return asset;
    if (global_wad.loaded38 != 0)
        asset = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(signature, type, global_wad.header60);
    if (asset == 0)
        asset = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(signature, type, global_wad.header48);
    return asset;
}
