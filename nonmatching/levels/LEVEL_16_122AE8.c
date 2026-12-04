/* USA LEVEL_16.REL:0x122AE8. Initializes a skin preview from the resource list. */

typedef struct SkinModel {
    int unknown00;
    int table_offset;
    int *table;
    char pad0c[0x14];
    unsigned int key;
    char pad24[0x10];
} SkinModel;

typedef struct SkinResource {
    char pad00[4];
    SkinModel *models;
    char pad08[0x1C];
    unsigned int key;
    char pad28[0x14];
    unsigned char model_count;
    char pad3d[7];
} SkinResource;

typedef struct ResourceList {
    char pad00[0x34];
    SkinResource *entries;
    unsigned int count;
} ResourceList;

typedef struct Preview {
    char pad00[0x5C];
    float transform[16];
    int index;
    unsigned int color;
    float scale;
    unsigned char flags;
    char padA9;
    unsigned short state;
    SkinModel *model;
    char records[0x50];
} Preview;

extern unsigned int D_001B4C48[];
extern ResourceList *D_001B48A0;
extern const float D_001CCC80[16];
extern const float D_001BC9A4;
extern int MEMCARD_GetDanSkinUnlocked__Fv(void);
extern int func_1229A0(Preview *preview);
extern int func_0A3100(Preview *preview);
extern void func_07D808(char *object, int value);
extern void func_07A990(int *object);

static __inline__ SkinResource *find_resource(unsigned int key)
{
    ResourceList *list = D_001B48A0;
    unsigned int i;

    for (i = 0; i < list->count; i++) {
        if (list->entries[i].key == key)
            return &list->entries[i];
    }
    return 0;
}

int func_122AE8(Preview *preview, unsigned int skin_index)
{
    SkinResource *resource;
    SkinModel *models;
    int j;
    float *transform;

    if (D_001B4C48[skin_index] == 0xF0D4EEDDu
        && !MEMCARD_GetDanSkinUnlocked__Fv())
        return func_1229A0(preview);

    resource = find_resource(0xC7358C6Bu);
    if (!resource)
        return 0;

    models = resource->models;
    preview->model = models;
    for (j = 0; j < resource->model_count; j++) {
        if (models[j].key == D_001B4C48[skin_index]) {
            preview->model = &models[j];
            break;
        }
    }

    preview->state = 0;
    preview->flags = 0;
    preview->index = 0;
    transform = preview->transform;
    transform[8] = D_001CCC80[8];
    transform[9] = D_001CCC80[9];
    transform[10] = D_001CCC80[10];
    transform[11] = D_001CCC80[11];
    transform[0] = D_001CCC80[0];
    transform[1] = D_001CCC80[1];
    transform[2] = D_001CCC80[2];
    transform[3] = D_001CCC80[3];
    transform[4] = D_001CCC80[4];
    transform[5] = D_001CCC80[5];
    transform[6] = D_001CCC80[6];
    transform[7] = D_001CCC80[7];
    transform[12] = D_001CCC80[12];
    transform[13] = D_001CCC80[13];
    transform[14] = D_001CCC80[14];
    transform[15] = D_001CCC80[15];
    transform[10] = 4.0f;
    transform[14] = -1.0f;
    transform[0] = 4.0f;
    transform[5] = 4.0f;
    preview->scale = D_001BC9A4;

    func_0A3100(preview);
    func_07D808((char *)preview, 1);
    func_07A990((int *)preview);
    return 1;
}
