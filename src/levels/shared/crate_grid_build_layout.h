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
