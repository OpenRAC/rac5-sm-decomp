/*
 * USA boot SCUS_976.15, 0x01E90568..0x01E90694, followed by four alignment bytes.
 * Reconstructed from retail. Loads the transition WAD and its companion,
 * splits the companion into EE headers and IOP payloads, and records the
 * sound asset table, count, mapped IOP address word and payload size.
 * When either sound asset is absent, only the table and count are cleared.
 * The first WAD load is tested, and the second load result is discarded.
 * WAD_Load retries until it can return success.
 * The pinned boot GNU route (-O2 -G0) reproduces all 300 bytes at the
 * retail address and the object of the retained witness.
 */
typedef struct WAD_HEADER WAD_HEADER;

typedef struct {
    unsigned char pad00[0x38];
    unsigned int field38;
    unsigned char pad3C[0xC];
    unsigned int field48;
    unsigned int field4C;
    unsigned int field50;
    WAD_HEADER *field54;
    unsigned int *field58;
    unsigned int field5C;
    unsigned int field60;
    unsigned int field64;
    unsigned int field68;
} tMcpGlobals;

extern tMcpGlobals g_McpGlobals;
extern const char D_01F1FEA0[];
extern const char D_01F1FEB0[];
extern void *g_IOP_Buffer;
extern WAD_HEADER *G_TransitionWadCompacted;
extern unsigned int D_01EF6980;
extern unsigned int D_01EF697C;

extern int WAD_Load__FPCcPP10WAD_HEADERPPUc(const char *name, void *header, void *data);
extern void *GetBufferCachePtr__Fv(void);
extern unsigned char *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
    unsigned int signature, int type, void *header);
extern WAD_HEADER *GLOBALWAD_SplitWadToIOP__FP10WAD_HEADERPvUiRUi(
    WAD_HEADER *header, void *buffer, unsigned int size, unsigned int *used);

int GLOBALWAD_LoadTransitionWad__Fv(void) {
    WAD_HEADER *header;
    unsigned char *buffer;
    unsigned int used;
    unsigned char *asset;
    unsigned char *second;
    tMcpGlobals *g = &g_McpGlobals;

    if (!WAD_Load__FPCcPP10WAD_HEADERPPUc(D_01F1FEA0, &g->field54, 0)) {
        return 0;
    }
    buffer = GetBufferCachePtr__Fv();
    if (buffer == 0) {
        return 0;
    }
    WAD_Load__FPCcPP10WAD_HEADERPPUc(D_01F1FEB0, &header, &buffer);
    asset = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
        0xAABBCC9F, 4, g->field54);
    used = 0;
    G_TransitionWadCompacted = GLOBALWAD_SplitWadToIOP__FP10WAD_HEADERPvUiRUi(
        header, g_IOP_Buffer, 0xD4800, &used);
    second = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
        0xAABBCCA0, 4, G_TransitionWadCompacted);
    if (asset != 0 && second != 0) {
        asset += 0xC0;
        D_01EF6980 = *(unsigned int *)(second + 0x7C);
        D_01EF697C = *(unsigned int *)(second + 0x68);
        g_McpGlobals.field5C = *(unsigned int *)asset & 0xFFFFFF;
        g_McpGlobals.field58 = (unsigned int *)(asset + 4);
    } else {
        g_McpGlobals.field5C = 0;
        g_McpGlobals.field58 = 0;
    }
    return 1;
}
