/*
 * USA LEVEL_01:0x1CB728. Builds the spatial grid and work buffers for
 * a crate scene. Based on the multiplayer reconstruction in LEVEL_16_184410.c.
 * The campaign grid keeps the maximum occupancy without doubling it.
 * The pinned GNU EE link is exact in LEVEL_01. At the other nine placements
 * the first difference is the tables address at +0x04 (+0x0C in LEVEL_10).
 * Revisit after the strict resolver can bind the per-module tables, file
 * path, asset holder and four callees for one shared source.
 */

typedef struct {
    unsigned char pad00[0x18];
    unsigned int word18;
    unsigned char pad1C[4];
    unsigned int word20;
    unsigned char pad24[4];
    unsigned char loaded;
} CrateTables;

typedef struct {
    unsigned int word00;
    unsigned int word04;
    unsigned int word08;
    unsigned int word0C;
} CrateAssetWords;

typedef struct {
    CrateAssetWords *asset;
} CrateAsset;

typedef struct {
    int word00;
    void *model;
    unsigned char pad08[0x2C];
} GroupRecord;

typedef struct {
    unsigned char pad00[0x44];
    unsigned char group;
    unsigned char pad45[0x3B];
} GridItem;

typedef struct {
    unsigned char pad00[0xB0];
    unsigned char *buffer;
    int wordB4;
    int capacity;
} Group;

typedef struct {
    int word00;
    int active;
} CrateNode;

typedef struct {
    float scale;
    unsigned char useDimColors;
} CrateConfig;

typedef struct {
    int word00;
    GroupRecord *groups;
    int word08;
    GridItem *items;
    unsigned char pad10[0x20];
    int itemCount;
    unsigned char pad34[8];
    unsigned char groupCount;
} CrateSpec;

typedef struct {
    unsigned short *cells;
    unsigned char *indices;
    int width;
    int height;
} CrateGrid;

typedef struct {
    CrateConfig *config;
    CrateSpec *spec;
    Group *groups;
    CrateNode *nodes;
    CrateGrid grid;
    unsigned char pad20[0x24];
    unsigned int word44;
    unsigned int word48;
    unsigned int word4C;
} CrateScene;

extern CrateTables D_00398818;
extern char D_0022A410[];
extern CrateAsset D_00206D90;

extern void func_1CB590(void);
extern void func_1CB100(CrateGrid *grid, GridItem *items, int count, float scale);
extern void *func_10F7A0(unsigned int size, int flags, char *file, unsigned int line);
extern void func_0340B8(Group *group, void *model, unsigned int mask);

void func_1CB728(CrateScene *scene, CrateConfig *config, CrateSpec *spec)
{
    int itemCount;
    GridItem *items;
    int groupCount;
    GroupRecord *records;
    Group *groups;
    int capacity;
    int i;
    int j;
    unsigned char *buffer;
    CrateNode *nodes;
    CrateNode *node;
    CrateNode *end;

    if (D_00398818.loaded == 0) {
        func_1CB590();
    }

    items = spec->items;
    itemCount = spec->itemCount;
    func_1CB100(&scene->grid, items, itemCount, config->scale);

    groupCount = spec->groupCount;
    records = spec->groups;
    groups = func_10F7A0(groupCount * sizeof(Group), 0, D_0022A410, 0x2F8);

    capacity = 0;
    for (i = 0; i != groupCount; i++) {
        Group *group = &groups[i];
        unsigned short *cell;
        unsigned short *cellEnd;
        int maxCount;

        func_0340B8(group, records[i].model, 0xFFFF);

        cell = scene->grid.cells;
        cellEnd = cell + scene->grid.width * scene->grid.height;
        maxCount = 0;
        if (cell != cellEnd) {
            unsigned char *indices = scene->grid.indices;
            do {
                unsigned char *p = indices + cell[0];
                unsigned char *pEnd = indices + cell[1];
                int count = 0;
                while (p != pEnd) {
                    if (((GridItem *)((char *)items + (*p << 7)))->group == i) {
                        count++;
                    }
                    p++;
                }
                if (count >= maxCount) {
                    maxCount = count;
                }
                cell++;
            } while (cell != cellEnd);
        }
        group->capacity = maxCount;
        capacity += maxCount;
    }

    buffer = func_10F7A0(capacity * 16, 0, D_0022A410, 0x31C);
    for (j = 0; j != groupCount; j++) {
        groups[j].buffer = buffer;
        buffer += groups[j].capacity * 16;
    }

    nodes = func_10F7A0(itemCount * 8, 0, D_0022A410, 0x326);
    node = nodes;
    end = nodes + itemCount;
    while (node != end) {
        node->active = 0;
        node++;
    }

    scene->spec = spec;
    scene->groups = groups;
    scene->nodes = nodes;
    scene->config = config;

    if (config->useDimColors != 0) {
        scene->word44 = (D_00206D90.asset->word00 & 0x00FEFEFEU) >> 1;
        scene->word48 = D_00398818.word18;
        scene->word4C = D_00398818.word20;
    } else {
        scene->word44 = D_00206D90.asset->word00;
        scene->word48 = D_00206D90.asset->word04;
        scene->word4C = D_00206D90.asset->word0C;
    }
}
