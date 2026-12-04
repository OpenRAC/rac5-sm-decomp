/* Look up a signature and asset type in a WAD bucket chain.
 * A type-0x14 entry resolves through its target. If the alias is unmapped,
 * retain the retail conditional copies of the target's mapped-data fields.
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

void *func_01EF10(unsigned int signature, int type, void *header) {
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
