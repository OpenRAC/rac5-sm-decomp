/* USA SCUS_976.15 boot: GLOBALWAD_Load__Fv, 0x01E90128, 280 bytes.
 * Reconstructed from the retail boot, following the retained body in
 * nonmatching/boot/GLOBALWAD_Load__Fv.c. The lookup declaration describes
 * the four arguments passed by the retail sound fixup, including its
 * word-sized location output, and the asset pointer it returns.
 */
typedef struct {
    unsigned char pad00[0x38];
    unsigned int field38;
    unsigned char pad3C[0xC];
    unsigned int field48;
    unsigned int field4C;
    unsigned int field50;
    unsigned int field54;
    unsigned int field58;
    unsigned int field5C;
    unsigned int field60;
    unsigned int field64;
    unsigned int field68;
} tMcpGlobals;

extern tMcpGlobals g_McpGlobals;
extern const char D_01F1FE50[];
extern const char D_01F1FE68[];
extern unsigned int D_01EF6974;

extern int WAD_Load__FPCcPP10WAD_HEADERPPUc(const char *name, void *header, void *data);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned char *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
    unsigned int signature, int type, void *header);
extern unsigned int SND_FixupSoundSignatures__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int *data, void *buffer, void *callback);
extern void *GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID(
    int *out_location, unsigned int signature, int type, int location);
extern int GLOBALWAD_LoadTransitionWad__Fv(void);

int GLOBALWAD_Load__Fv(void) {
    void *header;
    void *buffer;
    unsigned char *asset;
    unsigned char *second;
    tMcpGlobals *g = &g_McpGlobals;

    if (!WAD_Load__FPCcPP10WAD_HEADERPPUc(D_01F1FE50, &g->field48, 0)) {
        return 0;
    }
    buffer = GetBufferCachePtr__Fv();
    if (buffer == 0) {
        return 0;
    }
    WAD_Load__FPCcPP10WAD_HEADERPPUc(D_01F1FE68, &header, &buffer);
    asset = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
        0xAABBCC9F, 4, (void *)g->field48);
    if (header != 0) {
        second = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
            0xAABBCCA0, 4, header);
    } else {
        second = 0;
    }
    if (asset != 0 && second != 0) {
        asset += 0xC0;
        D_01EF6974 =
            SND_FixupSoundSignatures__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
                (unsigned int *)asset, second + 0xC0,
                (void *)GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID);

        g_McpGlobals.field50 = *(unsigned int *)asset & 0xFFFFFF;
        g_McpGlobals.field4C = (unsigned int)(asset + 4);
    } else {
        g_McpGlobals.field50 = 0;
        g_McpGlobals.field4C = 0;
    }
    return GLOBALWAD_LoadTransitionWad__Fv();
}
