/* RAC5 role
 * Symbol: GDEMESH_RenderTieMeshImmediate__FP7MATRIX4PC14GDE_Header_PS2UcUibN24
 * Name: GDEMESH_RenderTieMeshImmediate
 * Kind: recovered
 * Subsystem: Graphics / Meshes
 * Confidence: high
 * Behavior: Draws one part of a mesh whose type word is 0x10000004 and does
 *   nothing for another type. When asked for, it first sets up the lights near
 *   the position of the matrix. It queues two constant vectors for the vector
 *   unit, selects program 0x14 or 0x12, loads the matrix scaled by the part
 *   scale over 100 and queues the inverse length of its front axis. Then it
 *   queues every geometry block whose bit is set in the mask, once without
 *   materials when the material flag is clear, and once with the material of
 *   each block activated when it is set (the second pass always runs).
 * Evidence: The boot symbol table names this address and its parameter
 *   types. The code calls
 *   LIGHT_SetupLightsNearPoint__FPC4VEC314LIGHTING_MODELUiPC9NodeLight,
 *   SYSTEM_ActivateMicrocode__F13PS2_MICROCODE and
 *   MATERIAL_Activate__FPC12Material_PS2UiUib, and the level modules hold the
 *   same body. The meaning of the two vector unit programs is not established.
 * Scope: SCUS_976.15, BOOT 0x01E86438, one placement
 */

/* USA boot 0x01E86438, 1044 bytes. */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct Tag {
    int word[4];
} Tag;

typedef struct DisplayList {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct DisplayDouble {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct Material {
    char pad00[0xF8];
} Material;

typedef struct Block {
    char pad00[2];
    unsigned char material;
    unsigned char bit;
    unsigned int bytes;
    void *data;
} Block;

typedef struct Part {
    char pad00[4];
    float scale;
    char pad08[4];
    unsigned int count;
    Block *blocks;
    char pad14[0x10];
} Part;

typedef struct PartTable {
    char pad00[8];
    Part parts[1];
} PartTable;

typedef struct Mesh {
    int pad00;
    unsigned int kind;
    int pad08;
    Material *materials;
    char pad10[0xC];
    PartTable *table;
} Mesh;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern const Vec4 D_01F1F128;

extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_DirtyAllMatrices(void) __asm__("DirtyAllMatricies__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_Scale(Vec3 *scale) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_StoreMatrix(Matrix *matrix) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void List_AddWords(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void List_AddReference(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void LIGHT_SetupLightsNearPoint__FPC4VEC314LIGHTING_MODELUiPC9NodeLight(const Vec3 *position, int model, unsigned int count, const void *lights);
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int program);
extern void SYSTEM_UpdateMatricies__Fv(void);
extern void TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(int a, int b);
extern void TexScale__Q34scee3Psp2Guff(float a, float b);
extern int MATERIAL_Activate__FPC12Material_PS2UiUib(const Material *material, unsigned int layer, unsigned int frame, int upload_color);

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void SendVector(DisplayList *list, unsigned int command, Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

void GDEMESH_RenderTieMeshImmediate__FP7MATRIX4PC14GDE_Header_PS2UcUibN24(Matrix *matrix, Mesh *mesh, unsigned char index, unsigned int mask, int materials, int special, int lights)
{
    Vec4 first;
    Vec4 second;
    Vec3 scale;
    Matrix scaled;
    Vec4 inverse;
    Vec4 *lengths;
    DisplayList *list;
    Part *part;
    DisplayDouble *lists;
    float length;
    unsigned int i;
    unsigned int j;

    if (mesh->kind != 0x10000004)
        return;
    list = db_dlist.list;
    if (lights)
        LIGHT_SetupLightsNearPoint__FPC4VEC314LIGHTING_MODELUiPC9NodeLight((const Vec3 *)&matrix->position, 2, 0, 0);
    Clear(&first);
    first.w = 1.0f;
    second = D_01F1F128;
    SendVector(list, 0x6C01001C, &first);
    SendVector(list, 0x6C01001D, &second);
    if (special)
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0x14);
    else
        SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(0x12);
    part = &mesh->table->parts[index];
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    Gum_LoadMatrix(matrix);
    Gum_DirtyAllMatrices();
    Gum_UpdateMatrix();
    scale.x = part->scale * 0.01f;
    scale.y = part->scale * 0.01f;
    scale.z = part->scale * 0.01f;
    Gum_Scale(&scale);
    Gum_UpdateMatrix();
    Gum_StoreMatrix(&scaled);
    length = sqrtf(scaled.front.x * scaled.front.x + scaled.front.y * scaled.front.y + scaled.front.z * scaled.front.z);
    length = 1.0f / length;
    lengths = &inverse;
    memset(lengths, 0, sizeof(*lengths));
    inverse.x = length;
    inverse.y = length;
    inverse.z = length;
    inverse.w = 1.0f;
    List_AddWords(list, 0, lengths, 1);
    SYSTEM_UpdateMatricies__Fv();
    TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(0, 0);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    lists = &db_dlist;
    for (j = 0; j < part->count; j++) {
        Block *block = &part->blocks[j];

        if (((1 << block->bit) & mask) && !materials)
            List_AddReference(lists->list, block->data, block->bytes >> 4);
    }
    for (i = 0; i < part->count; i++) {
        Block *block = &part->blocks[i];

        if ((1 << block->bit) & mask) {
            if (materials)
                MATERIAL_Activate__FPC12Material_PS2UiUib(&mesh->materials[block->material], 0, 1, 0);
            List_AddReference(lists->list, block->data, block->bytes >> 4);
        }
    }
    Gum_PopMatrix();
    Gum_UpdateMatrix();
}
