/* RAC5 role
 * Symbol: func_069C60
 * Name: DrawQueuedModelPart
 * Kind: descriptive
 * Subsystem: Graphics / Model queue
 * Confidence: high
 * Behavior: Draws the first part of a mesh of kind 0x10000004 through the
 *   current display list. It loads the matrix scaled by one hundredth of the
 *   part's scale, sets the blend state, alpha test and depth test, sends a
 *   color constant whose fourth value comes from D_0014AF1C, sends the texture
 *   matrix and a vector filled with the given factor, and queues every
 *   geometry block whose bit is set in the mask and whose material has neither
 *   flag 4 nor flag 8 and is not of kind 1.
 * Evidence: The queue loop at 0x7ED68 passes each record's projection,
 *   asset, flags and computed factor to this function. The display list calls
 *   and the Gum matrix calls keep their original names, and func_0828E8 and
 *   func_082A08 are the bodies named SYSTEM_SetAlphaTestMode and
 *   SYSTEM_SetDepthTestMode. The meaning of D_0014AF1C is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x069C60, LEVEL_21.REL + 0x069C60; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x069C60 */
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
    char pad00[0x68];
    unsigned int flags;
    char pad6C[0x39];
    unsigned char kind;
    char padA6[0x52];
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
extern float D_0014AF1C;

extern void *memset(void *p, int c, unsigned int n);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void Gum_StoreMatrix(Matrix *matrix) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void List_SetBlend(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void List_AddWords(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void List_AddReference(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void func_073170(Matrix *matrix);
extern void func_082528(void);
extern int func_082600(int program);
extern void func_0828E8(int enable, int reference, int mode);
extern void func_082A08(int enable, int mode);
extern void func_0ECC60(Matrix *out, int unused, Matrix *in, float x, float y, float z);

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void EndBlock(DisplayList *list)
{
    unsigned int *words;

    *(Tag *)list->tag = g_cntTag;
    words = (unsigned int *)list->next;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0x13000000;
    list->next += 0x10;
    *(unsigned short *)list->tag = 1;
    list->tag = list->next;
    list->next += 0x10;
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

static inline void SendMatrix(DisplayList *list, unsigned int command, Matrix *m)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(u128 *)&m->right;
    *(u128 *)(list->next + 0x20) = *(u128 *)&m->up;
    *(u128 *)(list->next + 0x30) = *(u128 *)&m->front;
    *(u128 *)(list->next + 0x40) = *(u128 *)&m->position;
    *(unsigned short *)list->tag = 5;
    list->next += 0x50;
    list->tag = list->next;
    list->next += 0x10;
}

void func_069C60(Matrix *matrix, Mesh *mesh, unsigned int mask, float tint)
{
    DisplayDouble *lists = &db_dlist;
    Matrix scaled;
    Vec4 constant;
    Vec4 color;
    Matrix texture;
    Part *part;
    Vec4 *vector;
    unsigned int i;

    if (mesh->kind != 0x10000004)
        return;
    func_082600(0x15);
    part = &mesh->table->parts[0];
    Gum_MatrixMode(2);
    func_0ECC60(&scaled, 0, matrix, part->scale * 0.01f, part->scale * 0.01f, part->scale * 0.01f);
    Gum_LoadMatrix(&scaled);
    Gum_UpdateMatrix();
    func_073170(&scaled);
    List_SetBlend(lists->list, 0x4000000044UL);
    EndBlock(lists->list);
    vector = &color;
    Clear(vector);
    color.x = 128.0f;
    color.y = 128.0f;
    color.z = 128.0f;
    color.w = D_0014AF1C * 128.0f;
    constant = color;
    SendVector(lists->list, 0x6C01001B, &constant);
    func_0828E8(1, 0, 5);
    func_082A08(1, 2);
    Gum_MatrixMode(3);
    Gum_StoreMatrix(&texture);
    EndBlock(lists->list);
    SendMatrix(lists->list, 0x6C040032, &texture);
    EndBlock(lists->list);
    Clear(vector);
    color.x = tint;
    color.y = tint;
    color.z = tint;
    color.w = 1.0f;
    List_AddWords(lists->list, 0, vector, 1);
    Gum_UpdateMatrix();
    func_082528();
    EndBlock(lists->list);
    for (i = 0; i < part->count; i++) {
        Block *block = &part->blocks[i];

        if ((1 << block->bit) & mask) {
            Material *material = &mesh->materials[block->material];

            if (!(material->flags & 0xC) && material->kind != 1)
                List_AddReference(lists->list, block->data, block->bytes >> 4);
        }
    }
    EndBlock(lists->list);
}
