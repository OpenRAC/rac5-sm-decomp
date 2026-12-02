/*
 * USA LEVEL_01.REL, func_12AC08.
 * 784 retail bytes, 820 linked bytes, first difference at +0x3C.
 * Reopen when the entry-scan exit and the original cache and fallback call sites can be reproduced.
 */

struct Asset {
    int unused00;
    unsigned int primary;
    unsigned int secondary;
    unsigned int links;
    unsigned int links_end;
    unsigned int extra;
    unsigned int relocated;
    unsigned int *signatures;
    unsigned int key;
    char pad24[0x0c];
    unsigned char signature_count;
    unsigned char transition_bank;
    char pad32[2];
};

struct WadFile {
    char pad00[0x7c];
    void *io_context;
    char pad80[0x40];
    unsigned int signatures[2];
};

struct WadRecord {
    int unused00;
    unsigned int words[4];
    const unsigned char *name;
    unsigned int revision;
};

struct WadEntry {
    unsigned int id;
    struct WadRecord *record;
};

struct Request {
    unsigned int unused00;
    struct Asset *assets;
    char pad08[8];
    struct WadRecord *record;
    unsigned int words[4];
    unsigned int id;
    unsigned int name_hash;
    unsigned int revision;
    char pad30[0x0c];
    unsigned char asset_count;
};

extern struct WadEntry D_0021A820[];
extern unsigned int D_0021ACF8;
extern struct WadFile *G_TransitionWadCompacted;

extern unsigned int func_10F380(const unsigned char *);
extern struct WadFile *func_12A4B8(unsigned int, int);
extern struct WadFile *GetBufferCachePtr__Fv(void);
extern struct WadFile *func_129E78(unsigned int, int, struct WadFile *);
extern void func_12A360(void *, void *);
extern void func_12A338(unsigned int *, void *);
extern int GLOBALWAD_GetTransitionBankIndex__FP15WAD_FILE_HEADER(struct WadFile *);
extern int func_02F838(void);
extern int func_12BB38(struct WadFile *, unsigned int *);
extern unsigned int func_12BF28(struct WadFile *);
extern unsigned int func_12B1F0(struct WadFile *, int);
extern void *func_085290(unsigned int);
extern int func_12B8A0(struct WadFile *);
extern int func_12AB08(struct Asset *, struct WadFile *);
extern int func_12A5A0(int, int);

void func_12AC08(void *data, void *header)
{
    struct Request *request = data;
    struct WadEntry *entry;
    struct WadEntry *end_entry;
    struct WadRecord *record;
    struct Asset *asset;
    struct Asset *end_asset;
    struct WadFile *base;
    struct WadFile *cache;
    struct WadFile *file;
    unsigned int key;
    unsigned int index;

    (void)header;
    entry = D_0021A820;
    end_entry = entry + D_0021ACF8;
    while (entry < end_entry && entry->id != request->id)
        ++entry;
    if (entry == end_entry)
        return;

    record = entry->record;
    request->record = record;
    if (request->revision != record->revision)
        return;
    if (record->name && request->name_hash != func_10F380(record->name))
        return;

    request->words[0] = record->words[0];
    asset = request->assets;
    end_asset = asset + request->asset_count;
    request->words[1] = record->words[1];
    request->words[2] = record->words[2];
    request->words[3] = record->words[3];

    for (; asset < end_asset; ++asset) {
        key = asset->key ^ 0xaabbccddU;
        base = func_12A4B8(key, 4);
        cache = GetBufferCachePtr__Fv();
        if (!cache)
            return;

        file = 0;
        if (base) {
            file = func_129E78(key + 1, 4, cache);
            if (file) {
                func_12A360(base->signatures, file->signatures);
                asset->signatures = base->signatures + 2;
                asset->signature_count = (unsigned char)base->signatures[1];
                asset->transition_bank = 0xff;
            } else {
                file = func_129E78(key + 1, 4, G_TransitionWadCompacted);
                if (file) {
                    func_12A338(base->signatures, file->io_context);
                    asset->signatures = base->signatures + 2;
                    asset->signature_count = (unsigned char)base->signatures[1];
                    asset->transition_bank =
                        GLOBALWAD_GetTransitionBankIndex__FP15WAD_FILE_HEADER(file);
                }
            }
        }
        if (!file) {
            asset->signature_count = 0;
            asset->signatures = 0;
        }

        if (asset->secondary) {
            if (asset->primary == 0xb00ae093U) {
                asset->primary = func_02F838();
                if (!asset->primary)
                    goto clear_primary;
            } else {
                file = func_12A4B8(asset->primary, 5);
                if (!file || !func_12BB38(file, &asset->primary))
                    goto clear_primary;
            }
            file = func_12A4B8(asset->secondary, 5);
            if (!file)
                goto clear_primary;
            asset->secondary = func_12BF28(file);
            if (!asset->secondary)
                goto clear_primary;
        } else {
            file = func_12A4B8(asset->primary, 5);
            index = func_12B1F0(file, 0);
            if (index == (unsigned int)-1)
                goto clear_primary;
            asset->primary = (unsigned int)func_085290(index);
            if (!asset->primary)
                continue;
        }

        if (asset->extra) {
            file = func_12A4B8(asset->extra, 5);
            if (!file)
                goto clear_primary;
            asset->extra = func_12B8A0(file);
            if (!asset->extra)
                goto clear_primary;
        }

        if (asset->links) {
            file = func_12A4B8(asset->links, 5);
            if (!file || !func_12AB08(asset, file)) {
                asset->primary = 0;
                asset->secondary = 0;
                continue;
            }
        }

        asset->relocated = func_12A5A0(asset->relocated, 5);
        continue;

clear_primary:
        asset->primary = 0;
    }
}
