/* RAC5 role
 * Symbol: GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUiUi
 * Name: GDEMESH_RenderStaticMeshSimple
 * Kind: recovered
 * Subsystem: Graphics / Meshes
 * Confidence: high
 * Behavior: Draws a static mesh with one transform and one tint color. It
 *   looks the mesh up by index, sets the ambient light, the blend state, the
 *   scaled matrix and a fixed texture state, uploads the texture offset and
 *   the tint, then activates the material of every group and adds the packets
 *   of every part whose bit is set in the mask to the display list. An invalid
 *   index, a missing mesh or another mesh kind draws nothing.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. GDEMESH_GetMesh__FUi supplies the mesh and
 *   MATERIAL_Activate__FPC12Material_PS2UiUib the material state.
 *   g_LIGHT_MeshScaleValue receives the first element of the scaled matrix;
 *   the lighting code that reads it was not examined.
 * Scope: SCUS_976.15, BOOT 0x01E86850, one placement
 */

/* USA boot 0x01E86850, 1576 bytes. */
typedef unsigned int qword __attribute__((mode(TI)));

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    unsigned int w[4];
} GifTag;

typedef struct {
    int w00;
    char *cur;
    GifTag *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayListState;

typedef struct {
    char pad00[0xF8];
} Material;

typedef struct {
    unsigned short h00;
    unsigned short size;
    void *data;
    char pad08[0x10];
} Packet;

typedef struct {
    unsigned short bone;
    unsigned short count;
    Packet *packets;
    char pad08[8];
} Part;

typedef struct {
    unsigned short material;
    unsigned short count;
    Part *parts;
} Group;

typedef struct {
    int w00;
    float scale;
    char pad08[8];
    unsigned int count;
    Group *groups;
} Geometry;

typedef struct {
    int w00;
    unsigned int kind;
    int w08;
    Material *materials;
    char pad10[0xC];
    Geometry *geometry;
} Mesh;

extern DisplayListState db_dlist;
extern GifTag g_cntTag;
extern Matrix g_identityMatrix;
extern Vec4 D_01F1F128;
extern float g_LIGHT_MeshScaleValue;
extern unsigned char g_bDoubleTextures;

extern void LIGHT_SetAmbient__FUi(unsigned int color);
extern void dlib_displist_set_blend_state(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void dlib_displist_add_ref(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern Mesh *GDEMESH_GetMesh__FUi(unsigned int id);
extern int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int microcode);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int a);
extern void Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int a);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(Matrix *out, const Matrix *a, const Matrix *b);
extern void TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(int a, int b);
extern void TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(int a, int b);
extern void TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(int a, int b);
extern void AlphaFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(int function, unsigned char reference, unsigned char mask);
extern void BlendFunc__Q34scee3Psp2GuQ44scee3Psp2Gu15EBlendOperationQ44scee3Psp2Gu14EBlendFunctionT2UiUi(int a, int b, int c, int d, int e);
extern void TexScale__Q34scee3Psp2Guff(float u, float v);
extern void TexOffset__Q34scee3Psp2Guff(float u, float v);
extern void FlushTexTransform__Q34scee3Psp2Guv(void);
extern void SYSTEM_UpdateMatricies__Fv(void);
extern int MATERIAL_Activate__FPC12Material_PS2UiUib(Material *material, unsigned int slot, unsigned int frame, int uploadColor);
extern void *memset(void *to, int value, int size);
extern void MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

static inline void SetScale(Matrix *m, float scale)
{
    m->m[0] = scale;
    m->m[5] = scale;
    m->m[10] = scale;
}

static inline void Upload(DisplayList *list, unsigned int code, const Vec4 *value)
{
    *list->tag = g_cntTag;
    *(qword *)list->cur = 0;
    ((unsigned int *)list->cur)[3] = code;
    *(qword *)(list->cur + 0x10) = *(const qword *)value;
    *(unsigned short *)list->tag = 2;
    list->tag = (GifTag *)(list->cur + 0x20);
    list->cur += 0x30;
}

void GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUiUi(const Matrix *transform, unsigned int id, unsigned int color, unsigned int bones)
{
    Matrix scale;
    Matrix world;
    Vec4 offset;
    Vec4 tint;
    DisplayListState *lists;
    Mesh *mesh;
    Geometry *geometry;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    LIGHT_SetAmbient__FUi(color);
    lists = &db_dlist;
    dlib_displist_set_blend_state(lists->current, 0x44);
    if (id == 0xFFFFFFFF)
        return;
    mesh = GDEMESH_GetMesh__FUi(id);
    SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(5);
    if (mesh == 0)
        return;
    if (mesh->kind != 0x10000000)
        return;
    g_bDoubleTextures = 1;
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(8);
    geometry = mesh->geometry;
    scale = g_identityMatrix;
    SetScale(&scale, geometry->scale);
    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&world, &scale, transform);
    g_LIGHT_MeshScaleValue = world.m[0];
    MatrixMode(2);
    LoadMatrix(&world);
    UpdateMatrix();
    TexFilter__Q34scee3Psp2GuQ44scee3Psp2Gu18ETextureFilterModeT1(1, 1);
    TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
    TexWrap__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureWrapModeT1(0, 0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(0);
    AlphaFunc__Q34scee3Psp2GuQ44scee3Psp2Gu13ETestFunctionUcUc(6, 0xF, 0xFF);
    BlendFunc__Q34scee3Psp2GuQ44scee3Psp2Gu15EBlendOperationQ44scee3Psp2Gu14EBlendFunctionT2UiUi(0, 2, 3, 0, 0);
    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    TexScale__Q34scee3Psp2Guff(1.0f, 1.0f);
    TexOffset__Q34scee3Psp2Guff(0.0f, 0.0f);
    FlushTexTransform__Q34scee3Psp2Guv();
    memset(&offset, 0, 16);
    tint = D_01F1F128;
    tint.x = (float)(color & 0xFF) / 255.0f;
    tint.y = (float)((color >> 8) & 0xFF) / 255.0f;
    tint.z = (float)((color >> 16) & 0xFF) / 255.0f;
    tint.w = (float)((color >> 24) & 0xFF) / 255.0f;
    Upload(lists->current, 0x6C010019, &offset);
    Upload(lists->current, 0x6C01001A, &offset);
    Upload(lists->current, 0x6C01001B, &tint);
    SYSTEM_UpdateMatricies__Fv();
    for (i = 0; i < geometry->count; i++) {
        Group *group = &geometry->groups[i];

        MATERIAL_Activate__FPC12Material_PS2UiUib(&mesh->materials[group->material], 0, 1, 0);
        for (j = 0; j < group->count; j++) {
            Part *part = &group->parts[j];

            if ((1 << part->bone) & bones) {
                for (k = 0; k < part->count; k++) {
                    Packet *packet = &part->packets[k];

                    dlib_displist_add_ref(lists->current, packet->data, packet->size >> 4);
                }
            }
        }
    }
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);
    g_bDoubleTextures = 0;
}
