/* SCUS_976.15 boot, 0x01E8DDA8..0x01E8E458.
 * Isolated pinned GNU compile and SN link at -O2 -G0 emit 1664 of 1712 bytes.
 * The first difference is +0x2C in the null-file branch displacement.
 * Reopen with a recovered GDE kind declaration and switch lowering that
 * reproduces the branch tree, then check the material-group offset lifetimes.
 * Failed loads can leave the allocated resource slot and a negative load state.
 */
typedef struct {
    unsigned short textureCount;
    unsigned short reserved;
    unsigned short textureRef[8];
    unsigned short textureHandle[20];
} GdeMaterialGroup;

typedef struct Material_PS2 {
    unsigned char unknown00[0x60];
    unsigned int runtimeWord;
    unsigned char unknown64[8];
    unsigned int groupCount;
    GdeMaterialGroup groups[2];
    unsigned char unknownE8[16];
} Material_PS2;

typedef struct {
    unsigned int signature;
    unsigned char unknown04[16];
} GdeTextureRef;

typedef struct {
    unsigned char unknown00[20];
    unsigned int material;
    unsigned int data18;
    unsigned int data1C;
} GdeRenderEntry;

typedef struct {
    unsigned short unknown00;
    unsigned short count;
    unsigned int data;
    unsigned char unknown08[16];
} GdeSkinPart;

typedef struct {
    unsigned short unknown00;
    unsigned short partCount;
    GdeSkinPart *parts;
    unsigned short renderCount;
    unsigned short unknown0A;
    GdeRenderEntry *render;
} GdeSkinGroup;

typedef struct {
    unsigned short unknown00;
    unsigned short groupCount;
    GdeSkinGroup *groups;
} GdeSkinModel;

typedef struct {
    unsigned int version;
    unsigned char unknown04[12];
    unsigned int count;
    GdeSkinModel *models;
} GdeSkinData;

typedef struct {
    unsigned char unknown00[8];
    unsigned int data;
} GdeMeshPart;

typedef struct {
    unsigned int unknown00;
    float scale;
    unsigned int unknown08;
    unsigned int partCount;
    GdeMeshPart *parts;
    unsigned short renderCount;
    unsigned short unknown16;
    GdeRenderEntry *render;
    unsigned int unknown1C;
    unsigned int data20;
} GdeMeshModel;

typedef struct {
    unsigned int version;
    unsigned int count;
    GdeMeshModel models[1];
} GdeMeshData;

typedef struct {
    unsigned int version;
    int kind;
    unsigned int materialCount;
    Material_PS2 *materials;
    unsigned int textureCount;
    GdeTextureRef *textures;
    void *self;
    void *modelData;
} GdeHeader;

typedef struct WAD_FILE_HEADER {
    unsigned char unknown00[0x68];
    unsigned int size;
    unsigned char unknown6C[12];
    int loadState;
    unsigned int handle;
    unsigned char unknown80[64];
    GdeHeader gde;
} WAD_FILE_HEADER;

typedef char GdeMaterialStride[sizeof(Material_PS2) == 248 ? 1 : -1];
typedef char GdeMeshModelStride[sizeof(GdeMeshModel) == 36 ? 1 : -1];

extern unsigned int gENG_nResources;
extern void *gENG_InstanceResources[256];
extern unsigned int GDEMESH_GetFreeMeshResourceHandle__Fv(void);
extern WAD_FILE_HEADER *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);
extern unsigned int TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *file);
extern void MATERIAL_RegisterForUpdate__FP12Material_PS2(Material_PS2 *material);
extern void MEM_AddAssetUsage__F12MEMAssetTypeUi(int type, unsigned int size);

#define REBASE(image, value) ((unsigned int)(image) + (unsigned int)(value))

unsigned int LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(WAD_FILE_HEADER *file, unsigned char option)
{
    unsigned int textures[1024];
    GdeHeader *gde;
    void **resource;
    unsigned int handle, size, i, j, k;
    int relocate, kind;

    if (file == 0 || file->loadState < 0)
        return (unsigned int)-1;

    gde = &file->gde;
    for (resource = gENG_InstanceResources; resource < gENG_InstanceResources + gENG_nResources; resource++) {
        if (*resource == gde)
            return file->handle;
    }

    relocate = 0;
    if (file->loadState == 0) {
        relocate = 1;
        file->loadState = -1;
    }
    size = file->size;
    file->handle = (unsigned int)-1;
    handle = GDEMESH_GetFreeMeshResourceHandle__Fv();
    if (handle == (unsigned int)-1)
        return (unsigned int)-1;
    gENG_InstanceResources[handle] = gde;
    kind = gde->kind;
    if (gde->version != 0x10001)
        return (unsigned int)-1;

    if (relocate) {
        gde->materials = (Material_PS2 *)REBASE(gde, gde->materials);
        gde->textures = (GdeTextureRef *)REBASE(gde, gde->textures);
    }
    for (i = 0; i < gde->textureCount; i++) {
        textures[i] = TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(
            LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(gde->textures[i].signature, 8));
    }
    for (i = 0; i < gde->materialCount; i++) {
        gde->materials[i].runtimeWord = 0;
        MATERIAL_RegisterForUpdate__FP12Material_PS2(&gde->materials[i]);
        for (j = 0; j < gde->materials[i].groupCount; j++) {
            for (k = 0; k < gde->materials[i].groups[j].textureCount; k++) {
                GdeMaterialGroup *group = &gde->materials[i].groups[j];
                group->textureHandle[k] = textures[group->textureRef[k]];
            }
        }
    }

    switch (kind) {
    case 0x10000003: {
        unsigned int *model;

        if (relocate)
            gde->modelData = (void *)REBASE(gde, gde->modelData);
        model = gde->modelData;
        if (model[0] != 2)
            return (unsigned int)-1;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(5, size);
        if (relocate)
            model[10] = REBASE(gde, model[10]);
        break;
    }
    case 0x10000006: {
        unsigned int *model;

        if (relocate)
            gde->modelData = (void *)REBASE(gde, gde->modelData);
        model = gde->modelData;
        if (model[0] != 2)
            return (unsigned int)-1;
        if (relocate) {
            model[10] = REBASE(gde, model[10]);
            model[11] = REBASE(gde, model[11]);
            model[12] = REBASE(gde, model[12]);
            model[14] = REBASE(gde, model[14]);
            model[15] = REBASE(gde, model[15]);
            model[17] = REBASE(gde, model[17]);
        }
        break;
    }
    case 0x10000000: {
        GdeSkinData *skin;

        if (relocate)
            gde->modelData = (void *)REBASE(gde, gde->modelData);
        skin = gde->modelData;
        if (skin->version != 3)
            return (unsigned int)-1;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(2, size);
        if (relocate)
            skin->models = (GdeSkinModel *)REBASE(gde, skin->models);
        for (i = 0; i < skin->count; i++) {
            GdeSkinModel *model = &skin->models[i];

            if (relocate)
                model->groups = (GdeSkinGroup *)REBASE(gde, model->groups);
            for (j = 0; j < model->groupCount; j++) {
                GdeSkinGroup *group = &model->groups[j];

                if (relocate)
                    group->parts = (GdeSkinPart *)REBASE(gde, group->parts);
                for (k = 0; k < group->partCount; k++) {
                    GdeSkinPart *part = &group->parts[k];

                    if (part->count != 0 && relocate)
                        part->data = REBASE(gde, part->data);
                }
                if (relocate) {
                    group->render = (GdeRenderEntry *)REBASE(gde, group->render);
                    for (k = 0; k < group->renderCount; k++) {
                        GdeRenderEntry *entry = &group->render[k];

                        entry->data18 = REBASE(gde, entry->data18);
                        entry->data1C = REBASE(gde, entry->data1C);
                        entry->material = (unsigned int)&gde->materials[entry->material];
                    }
                }
            }
        }
        break;
    }
    case 0x10000004: {
        GdeMeshData *mesh;

        if (relocate)
            gde->modelData = (void *)REBASE(gde, gde->modelData);
        mesh = gde->modelData;
        if (mesh->version != 3)
            return (unsigned int)-1;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(4, size);
        for (i = 0; i < mesh->count; i++) {
            GdeMeshModel *model = &mesh->models[i];

            if (relocate) {
                model->scale *= 1.0f / 32768.0f;
                model->parts = (GdeMeshPart *)REBASE(gde, model->parts);
                model->data20 = REBASE(gde, model->data20);
                for (j = 0; j < model->partCount; j++)
                    model->parts[j].data = REBASE(gde, model->parts[j].data);
                model->render = (GdeRenderEntry *)REBASE(gde, model->render);
                for (j = 0; j < model->renderCount; j++) {
                    GdeRenderEntry *entry = &model->render[j];

                    entry->data18 = REBASE(gde, entry->data18);
                    entry->data1C = REBASE(gde, entry->data1C);
                    entry->material = (unsigned int)&gde->materials[entry->material];
                }
            }
        }
        gde->self = gde;
        break;
    }
    default:
        return (unsigned int)-1;
    }

    file->handle = handle;
    file->loadState = 1;
    return handle;
}
