/* RAC5 role
 * Symbol: LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2
 * Name: LOAD_CHARACTER_SkinGdeFile
 * Kind: recovered
 * Subsystem: Asset loading / WAD files
 * Confidence: high
 * Behavior: Prepares the skin model embedded at offset 0xC0 of a character
 *   file. On first use it runs the fix-up func_01E8E4B0, returning 0 when that
 *   fails, and marks the file as prepared. It then adds the file size to the
 *   memory statistics, loads every texture that the texture groups of every
 *   mesh name, stores the texture numbers in the groups, writes the model
 *   pointer through the second argument and returns 1.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. LOADER_FindAssetsBySignature is asked for assets of type 8 and its
 *   result goes to TEXMGR_LoadTexture. Fields of the model that this body does
 *   not touch are unknown.
 * Scope: SCUS_976.15, BOOT 0x01E8E648, one placement
 */

/* USA boot 0x01E8E648, 440 bytes. */
typedef struct {
    unsigned short count;
    unsigned short pad;
    unsigned short index[8];
    unsigned short texture[8];
    unsigned int unknown[6];
} GdeSkinTexGroup;

typedef struct {
    unsigned char pad0[0x60];
    unsigned int f60;
    unsigned char pad64[0x8];
    unsigned int groupCount;
    GdeSkinTexGroup groups[2];
    unsigned char padE8[0x10];
} GdeSkinMesh;

typedef struct {
    unsigned int signature;
    unsigned char pad[0x10];
} GdeTexRef;

typedef struct {
    unsigned char pad0[0x8];
    unsigned int meshCount;
    GdeSkinMesh *meshes;
    unsigned char pad10[0x4];
    GdeTexRef *textures;
} GDE_Header_PS2;

typedef struct {
    unsigned char pad0[0x4];
    unsigned char name[0x64];
    unsigned int size;
    unsigned char pad6C[0xC];
    unsigned int initialised;
    unsigned char pad7C[0x44];
    GDE_Header_PS2 gde;
} WAD_FILE_HEADER;

extern int func_01E8E4B0(GDE_Header_PS2 *gde, void *name);
extern void MEM_AddAssetUsage__F12MEMAssetTypeUi(int type, unsigned int amount);
extern void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);
extern unsigned int TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(void *header);

int LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2(WAD_FILE_HEADER *file, GDE_Header_PS2 **out) {
    GDE_Header_PS2 *gde;
    unsigned int i;
    unsigned int j;
    int k;

    if (file == 0) {
        return 0;
    }
    gde = &file->gde;
    if (file->initialised == 0) {
        if (func_01E8E4B0(gde, file->name) == 0) {
            return 0;
        }
        file->initialised = 1;
    }
    MEM_AddAssetUsage__F12MEMAssetTypeUi(6, file->size);
    for (i = 0; i < gde->meshCount; i++) {
        gde->meshes[i].f60 = 0;
        for (j = 0; j < gde->meshes[i].groupCount; j++) {
            for (k = 0; k < gde->meshes[i].groups[j].count; k++) {
                gde->meshes[i].groups[j].texture[k] = TEXMGR_LoadTexture__FP15WAD_FILE_HEADER(
                    LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(
                        gde->textures[gde->meshes[i].groups[j].index[k]].signature, 8));
            }
        }
    }
    *out = gde;
    return 1;
}
