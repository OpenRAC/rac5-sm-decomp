/* SCUS_976.15 boot 0x01E7BD00. Builds and sorts a 203-entry particle-texture signature lookup.
 * Initializes the handle array to 2044 and applies asset lists in level,
 * optional overlay and base order.
 * SN link under pinned, as=pinned, -O2 -G0: 240 body bytes exact.
 * The signature table is existing read-only boot data.
 */
struct Asset;

typedef struct {
    int pad;
    struct Asset *first[1];
} tWadHeader;

struct TextureLookup {
    unsigned int signature;
    unsigned int slot;
};

typedef struct {
    unsigned char pad00[0x38];
    unsigned int field38;
    unsigned char pad3C[0xC];
    unsigned int field48;
    unsigned char pad4C[0x8];
    unsigned int field54;
    unsigned int field58;
    unsigned int field5C;
    unsigned int field60;
    unsigned int field64;
    unsigned int field68;
} tMcpGlobals;

extern tMcpGlobals g_McpGlobals;
extern void *g_pLevelWadData;
extern const unsigned int D_01F1EA00[203];
extern unsigned int g_ParticleTextureHandlesInternal[203];

extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *, const void *));
extern int func_01E7BBE0(const void *left, const void *right);
extern struct Asset *WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(
    int type, tWadHeader *wad);
extern void func_01E7BC08(struct Asset *asset, const struct TextureLookup *lookup);

void func_01E7BD00(void)
{
    struct TextureLookup lookup[203];
    struct Asset *asset;
    unsigned int i;

    for (i = 0; i < 203; ++i) {
        lookup[i].signature = D_01F1EA00[i];
        lookup[i].slot = i;
        g_ParticleTextureHandlesInternal[i] = 2044;
    }
    qsort(lookup, 203, sizeof(lookup[0]), func_01E7BBE0);
    asset = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(9, g_pLevelWadData);
    if (asset != 0)
        func_01E7BC08(asset, lookup);
    if (g_McpGlobals.field38 != 0) {
        asset = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(
            9, (tWadHeader *)g_McpGlobals.field60);
        if (asset != 0)
            func_01E7BC08(asset, lookup);
    }
    asset = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(
        9, (tWadHeader *)g_McpGlobals.field48);
    if (asset != 0)
        func_01E7BC08(asset, lookup);
}
