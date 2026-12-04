/* USA SCUS_976.15 boot: WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER,
 * 0x01E8D160..0x01E8D220. The 192-byte body ends at the return delay slot.
 * The following range contains a stack adjustment and the separately called
 * initializer at 0x01E8D228.
 *
 * Reconstructed from the retail boot. The 17 November 2026 independent SN link
 * matched all 192 bytes on the default GNU route. The gnu-ee-trial comparison
 * matched 71 of 192 bytes. An independent pinned -O2 -G0 link on 2 December
 * reproduced all 192 bytes with the caller-compatible interface and the layout
 * checked against WAD_OffsetsToPointers and GLOBALWAD_CopyAndFix.
 *
 * The bucket number is the low 10 signature bits XORed with the folded asset
 * type. A type 0x14 entry resolves to its link target. A nonzero target mapping
 * can populate an unmapped link's mapping and payload size. Its word at +0x78
 * is copied only when the corresponding link word is zero.
 *
 * Using a copy of the walk result and retaining the matched entry type preserve
 * the retail tests. Testing the walk variable directly produced 236 bytes.
 * Reloading the matched type produced 196 bytes.
 */
typedef struct Asset {
    unsigned int signature;
    unsigned char pad04[0x60];
    int type;
    unsigned int payload_size;
    struct Asset *next;
    unsigned char pad70[8];
    unsigned int field78;
    void *mapped_data;
    unsigned char pad80[4];
    struct Asset *link;
} tAsset;

typedef struct {
    unsigned char pad[0xC0];
    tAsset *bucket[0x400];
} tWadHeader;

void *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(unsigned int signature, int type, void *header) {
    tWadHeader *wad = header;
    tAsset *asset;
    tAsset *found;
    tAsset *link;
    int entry_type;

    if (wad == 0) {
        return 0;
    }
    if (signature == 0) {
        return 0;
    }
    for (asset = wad->bucket[(signature & 0x3FF) ^ ((unsigned int)type | ((unsigned int)type << 5))]; asset != 0;
         asset = asset->next) {
        if (asset->signature == signature) {
            entry_type = asset->type;
            if (entry_type == type || entry_type == 0x14) {
                break;
            }
        }
    }
    found = asset;
    if (found == 0) {
        return 0;
    }
    if (entry_type == 0x14) {
        link = asset->link;
        if (link != 0 && asset->mapped_data == 0 && link->mapped_data != 0) {
            asset->mapped_data = link->mapped_data;
            asset->payload_size = link->payload_size;
            if (asset->field78 == 0) {
                asset->field78 = link->field78;
            }
        }
        asset = link;
    }
    return asset;
}
