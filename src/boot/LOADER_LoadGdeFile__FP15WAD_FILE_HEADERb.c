/* RAC5 role
 * Symbol: LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb
 * Name: LOADER_LoadGdeFile
 * Kind: recovered
 * Subsystem: Asset loading / WAD files
 * Confidence: high
 * Behavior: Prepares a loaded model file and returns its handle. A file that
 *   is already registered returns its stored handle at once. Otherwise the
 *   header is stored in the table of model headers and its version is checked,
 *   every texture named in the header is loaded, and the slot numbers of each
 *   material layer are replaced by the loaded texture numbers. Depending on
 *   one of four model kinds it then turns the offsets of the body into
 *   pointers, only on the first run, and adds the file size to the matching
 *   memory total. An unknown kind, a wrong version or a full table returns
 *   0xFFFFFFFF.
 * Evidence: The boot symbol table names this address and the callees
 *   TEXMGR_LoadTexture__FP15WAD_FILE_HEADER,
 *   MATERIAL_RegisterForUpdate__FP12Material_PS2 and
 *   MEM_AddAssetUsage__F12MEMAssetTypeUi. The table is gENG_InstanceResources.
 *   The second parameter is never read and the names of the four model kinds
 *   are not known.
 * Scope: SCUS_976.15, BOOT 0x01E8DDA8, one placement
 */

/* USA boot 0x01E8DDA8, 1712 bytes. */
typedef struct {
    unsigned short count;
    unsigned short pad02;
    unsigned short slots[8];
    unsigned short textures[8];
    char pad24[0x18];
} Layer;

typedef struct {
    char pad00[0x60];
    int updates;
    char pad64[8];
    unsigned int layerCount;
    Layer layers[2];
    char padE8[0x10];
} Material;

typedef struct {
    unsigned int signature;
    char pad04[0x10];
} TextureName;

typedef struct {
    int version;
    int kind;
    unsigned int materialCount;
    Material *materials;
    unsigned int textureCount;
    TextureName *textures;
    void *base;
    void *body;
} Header;

typedef struct {
    char pad00[0x68];
    unsigned int size;
    char pad6C[0x0C];
    int state;
    unsigned int handle;
    char pad80[0x40];
    Header header;
} WadFile;

typedef struct {
    char pad00[0x14];
    Material *material;
    void *data;
    void *extra;
} Packet;

typedef struct {
    unsigned short pad00;
    unsigned short count;
    void *data;
    char pad08[0x10];
} Stream;

typedef struct {
    unsigned short pad00;
    unsigned short streamCount;
    Stream *streams;
    unsigned short packetCount;
    unsigned short pad0A;
    Packet *packets;
} Mesh;

typedef struct {
    unsigned short pad00;
    unsigned short meshCount;
    Mesh *meshes;
} Part;

typedef struct {
    int version;
    char pad04[0x0C];
    unsigned int partCount;
    Part *parts;
} Model;

typedef struct {
    int version;
    char pad04[0x24];
    void *data;
} Shell;

typedef struct {
    int pad00[2];
    void *data;
} Block;

typedef struct {
    int pad00;
    float scale;
    int pad08;
    unsigned int blockCount;
    Block *blocks;
    unsigned short packetCount;
    unsigned short pad16;
    Packet *packets;
    int pad1C;
    void *extra;
} Chunk;

typedef struct {
    int version;
    unsigned int chunkCount;
    Chunk chunks[1];
} Level;

typedef struct {
    int version;
    char pad04[0x24];
    void *data28;
    void *data2C;
    void *data30;
    int pad34;
    void *data38;
    void *data3C;
    int pad40;
    void *data44;
} Sky;

extern unsigned int gENG_nResources;
extern Header *gENG_InstanceResources[];

extern unsigned int GDEMESH_GetFreeMeshResourceHandle__Fv(void);
extern void MATERIAL_RegisterForUpdate__FP12Material_PS2(Material *material);
extern unsigned int TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(WadFile *file);
extern void MEM_AddAssetUsage__F12MEMAssetTypeUi(int type, unsigned int size);
extern void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

#define RELOCATE(base, field) ((field) = (void *)((char *)(base) + (int)(field)))
#define ADD_BASE(field, base) ((field) = (void *)((int)(field) + (int)(base)))

unsigned int LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(WadFile *file, int option)
{
    unsigned int textures[0x400];
    Header *header;
    Header **entry;
    unsigned int handle;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    int first;
    unsigned int size;
    int kind;

    if (file == 0 || file->state < 0)
        return 0xFFFFFFFF;
    header = &file->header;
    for (entry = gENG_InstanceResources; entry < gENG_InstanceResources + gENG_nResources; entry++) {
        if (*entry == header)
            return file->handle;
    }
    first = 0;
    if (file->state == 0) {
        first = 1;
        file->state = -1;
    }
    size = file->size;
    file->handle = 0xFFFFFFFF;
    handle = GDEMESH_GetFreeMeshResourceHandle__Fv();
    if (handle == 0xFFFFFFFF)
        return 0xFFFFFFFF;
    gENG_InstanceResources[handle] = header;
    kind = header->kind;
    if (header->version != 0x10001)
        return 0xFFFFFFFF;
    if (first) {
        RELOCATE(header, header->materials);
        RELOCATE(header, header->textures);
    }
    for (i = 0; i < header->textureCount; i++)
        textures[i] = TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(header->textures[i].signature, 8));
    for (i = 0; i < header->materialCount; i++) {
        header->materials[i].updates = 0;
        MATERIAL_RegisterForUpdate__FP12Material_PS2(&header->materials[i]);
        for (j = 0; j < header->materials[i].layerCount; j++) {
            for (k = 0; k < header->materials[i].layers[j].count; k++)
                header->materials[i].layers[j].textures[k] = textures[header->materials[i].layers[j].slots[k]];
        }
    }

    switch (kind) {
    case 0x10000001:
        return 0xFFFFFFFF;
    case 0x10000003: {
        Shell *shell;

        if (first)
            RELOCATE(header, header->body);
        shell = header->body;
        if (shell->version != 2)
            return 0xFFFFFFFF;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(5, size);
        if (first)
            RELOCATE(header, shell->data);
        break;
    }
    case 0x10000006: {
        Sky *sky;

        if (first)
            RELOCATE(header, header->body);
        sky = header->body;
        if (sky->version != 2)
            return 0xFFFFFFFF;
        if (first) {
            RELOCATE(header, sky->data38);
            RELOCATE(header, sky->data30);
            RELOCATE(header, sky->data28);
            RELOCATE(header, sky->data2C);
            RELOCATE(header, sky->data3C);
            RELOCATE(header, sky->data44);
        }
        break;
    }
    case 0x10000000: {
        Model *model;
        unsigned int i;

        if (first)
            RELOCATE(header, header->body);
        model = header->body;
        if (model->version != 3)
            return 0xFFFFFFFF;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(2, size);
        if (first)
            ADD_BASE(model->parts, header);
        for (i = 0; i < model->partCount; i++) {
            Part *part = &model->parts[i];
            unsigned int j;

            if (first)
                ADD_BASE(part->meshes, header);
            for (j = 0; j < part->meshCount; j++) {
                Mesh *mesh = &part->meshes[j];
                unsigned int k;

                if (first)
                    ADD_BASE(mesh->streams, header);
                for (k = 0; k < mesh->streamCount; k++) {
                    Stream *stream = &mesh->streams[k];
                    unsigned int m;

                    for (m = 0; m < 1; m++) {
                        if (stream->count) {
                            if (first)
                                ADD_BASE(stream->data, header);
                        }
                    }
                }
                if (first) {
                    unsigned int n;

                    ADD_BASE(mesh->packets, header);
                    for (n = 0; n < mesh->packetCount; n++) {
                        Packet *packet = &mesh->packets[n];

                        packet->material = &header->materials[(int)packet->material];
                        ADD_BASE(packet->data, header);
                        ADD_BASE(packet->extra, header);
                    }
                }
            }
        }
        break;
    }
    case 0x10000004: {
        Level *level;
        unsigned int i;

        if (first)
            RELOCATE(header, header->body);
        level = header->body;
        if (level->version != 3)
            return 0xFFFFFFFF;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(4, size);
        for (i = 0; i < level->chunkCount; i++) {
            Chunk *chunk = &level->chunks[i];
            unsigned int j;

            if (first) {
                RELOCATE(header, chunk->blocks);
                RELOCATE(header, chunk->extra);
                chunk->scale *= 3.0517578125e-05f;
                for (j = 0; j < chunk->blockCount; j++)
                    RELOCATE(header, chunk->blocks[j].data);
            }
            if (first) {
                unsigned int k;

                RELOCATE(header, chunk->packets);
                for (k = 0; k < chunk->packetCount; k++) {
                    Packet *packet = &chunk->packets[k];

                    packet->material = &header->materials[(int)packet->material];
                    RELOCATE(header, packet->data);
                    RELOCATE(header, packet->extra);
                }
            }
        }
        header->base = header;
        break;
    }
    case -1:
    default:
        return 0xFFFFFFFF;
    }
    file->handle = handle;
    file->state = 1;
    return handle;
}
