/* RAC5 role
 * Symbol: func_17DD68
 * Name: UpdateWaterWaves
 * Kind: descriptive
 * Subsystem: Rendering / Water
 * Confidence: high
 * Behavior: Advances the two clocks of the water surface by the elapsed
 *   time and queues its draw callback, which follows in the same interval.
 *   The callback finds the grid cell below the camera of the current view,
 *   sets up render states, lights and two moving texture offsets, and draws
 *   a square of tiles around that cell. Tiles farther than the near ones
 *   use the second part of the mesh and another vertex program, and tiles
 *   outside the view are skipped.
 * Evidence: The class table names the first function WaterWaves::update,
 *   and func_073790 is the call that queues a callback with its argument.
 *   The callback func_17DDB0 selects D_001E4090 or D_001E7A80 by the view
 *   index from func_000C10, tests each tile with the sphere test
 *   func_06E538 and sends the mesh blocks with the named display list
 *   imports.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17DD68; 1 USA placements
 */

/* USA LEVEL_16.REL:0x17DD68, 2660 bytes, 1 placement; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 2660 bytes, all equal. No matching credit.
 * Remaining difference: none in the bytes: the interval holds two functions, the update at
 * 0x17DD68 (68 bytes) and its draw callback at 0x17DDB0. Both are exact, but the placement
 * table counts the interval as one function.
 * Reopen after a review of the boundary at 0x17DDB0.
 */
/* LEVEL_16:0x17DD68 -- water surface: the update advances the two wave clocks and queues the draw call, which draws the tiles around the camera of the current view with waving textures. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct { int word[4]; } Tag;

typedef struct {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct {
    int pad00;
    u32 bytes;
    void *data;
} Block;

typedef struct {
    char pad00[4];
    float scale;
    char pad08[4];
    u32 count;
    Block *blocks;
    char pad14[0x10];
} Part;

typedef struct {
    char pad00[8];
    Part parts[1];
} PartTable;

typedef struct {
    char pad00[0xC];
    void *material;
    char pad10[0x1C - 0x10];
    PartTable *table;
} Mesh;

typedef struct {
    int pad00;
    Mesh *mesh;
    char pad08[0x34 - 0x08];
} Variant;

typedef struct {
    int pad00;
    Variant *variants;
} ClassInfo;

typedef struct {
    float height;
    float speed;
} Config;

typedef struct {
    Matrix matrix;
    ClassInfo *cls;
    u8 variant;
    char pad45[0x54 - 0x45];
    Config *config;
} Object;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern float D_001BE3B4;
extern float D_001BE3B8;
extern float D_001BE3BC;
extern float D_001BE3C0;
extern float D_001BE3C8;
extern float D_001BE3CC;
extern float D_001BE3D0;
extern float D_001BE3D4;
extern Matrix D_001CCC80;
extern Vec3 D_001D8EC8;
extern Vec3 D_001D8ED8;
extern Vec3 D_001D8EE8;
extern Vec4 D_001D8EF8;
extern Vec4 D_001D8F08;
extern Matrix D_001E4090;
extern Matrix D_001E7A80;

extern float sinf(float);
extern float cosf(float);
extern float sqrtf(float);
extern float floorf(float);
extern float fmodf(float, float);
extern void *memset(void *, int, u32);
extern void Gum_MatrixMode(int) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_PushMatrix(void) __asm__("PushMatrix__Q34scee3Psp3Gumv");
extern void Gum_PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void Gum_LoadMatrix(Matrix *) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_DirtyAllMatrices(void) __asm__("DirtyAllMatricies__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void Gum_Scale(Vec3 *) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void List_AddWords(DisplayList *, int, void *, int) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void List_AddReference(DisplayList *, void *, int) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void List_SetClamp(DisplayList *, int, int) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern int func_000C10(void);
extern int func_06E538(Vec4 *);
extern int func_073790(void *, void (*)(void *), u32);
extern void func_085408(void *, int, int, int);
extern void func_08FBC8(int);
extern void func_08FBE8(u32);
extern void func_08FCE8(u32);
extern void func_08FD30(u32);
extern void func_08FD38(int);
extern void func_08FD48(int, int);
extern void func_08FD50(int, int);
extern void func_08FD58(int, int);
extern void func_08FD68(float, float);
extern void func_08FD88(void);
extern void func_08FE40(float, float);
extern void func_08FE90(int, int, int, int, int);
extern void func_090E90(void);
extern int func_090F68(int);
extern void func_104B98(Vec4 *, Vec4 *, Vec4 *, float, float, float);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline Matrix *GetView(void)
{
    switch (func_000C10()) {
    case 0:
        return &D_001E4090;
    case 1:
        return &D_001E7A80;
    default:
        return &D_001E4090;
    }
}

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void SendVector(DisplayList *list, u32 command, Vec4 *v)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((u32 *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void Set3(Vec4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void SetW(Vec4 *v, float w)
{
    v->w = w;
}

static inline void SetScale(Matrix *m, float x, float y, float z)
{
    Vec4 *position = &m->position;

    func_104B98(&m->right, &m->up, &m->forward, x, y, z);
    Set3(position, 0.0f, 0.0f, 0.0f);
    m->right.w = m->up.w = m->forward.w = 0.0f;
    SetW(position, 1.0f);
}

static inline void Move(Vec4 *v, const Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

extern void func_17DDB0(void *);

void func_17DD68(void *argument, float elapsed)
{
    D_001BE3BC += elapsed;
    D_001BE3C0 += elapsed;
    func_073790(argument, func_17DDB0, 0);
}

static inline int IsFar(int x, int z)
{
    int d = x * x + z * z;
    int near = 2;

    return d > near;
}

/* RAC5 role
 * Symbol: func_17DDB0
 * Name: DrawWaterWaves
 * Kind: descriptive
 * Subsystem: Rendering / Water
 * Confidence: high
 * Behavior: Draw callback of the water surface. It finds the grid cell below
 *   the camera of the current view, sets render states, lights and two moving
 *   texture offsets, and draws a square of six by six tiles around that cell.
 *   Far tiles use the second part of the mesh; tiles outside the view are
 *   skipped.
 * Evidence: func_17DD68, the update of the class WaterWaves, queues it with
 *   func_073790. It tests each tile with func_06E538 and sends the mesh blocks
 *   with the named display list imports.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17DDB0; 1 USA placement
 */

void func_17DDB0(void *argument)
{
    Object *object = argument;
    Vec3 size;
    Vec4 sphere;
    Matrix axes;
    Matrix colors;
    Vec3 first;
    Vec3 second;
    Vec3 third;
    Vec4 ambient;
    Vec4 direct;
    Vec4 tint;
    Vec3 unit;
    Config *config = object->config;
    Mesh *mesh;
    Matrix *view;
    DisplayDouble *lists;
    DisplayList *list;
    PartTable *table;
    float half;
    float u;
    float v;
    int centerX;
    int centerZ;
    int x;
    int z;

    size.z = size.x = D_001BE3B8 + 0.0001f;
    size.y = (sinf(D_001BE3BC * config->speed) * 0.5f + 1.0f) * config->height;
    mesh = object->cls->variants[object->variant].mesh;
    if (mesh == 0)
        return;
    view = GetView();
    if (view == 0)
        return;
    centerX = (int)floorf(view->position.x / (D_001BE3B4 * D_001BE3B8) + 0.5f);
    centerZ = (int)floorf(view->position.z / (D_001BE3B4 * D_001BE3B8) + 0.5f);
    half = D_001BE3B4 * 0.5f * D_001BE3B8;
    sphere.w = Sqrt(half * 2.0f * half);
    func_08FBC8(9);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FBC8(1);
    func_08FCE8(0xFFFFFFFF);
    func_08FD30(0xFFCFCFCF);
    func_08FD38(0);
    axes = D_001CCC80;
    colors = D_001CCC80;
    first = D_001D8EC8;
    second = D_001D8ED8;
    third = D_001D8EE8;
    lists = &db_dlist;
    axes.right.x = first.x;
    axes.up.x = first.y;
    axes.forward.x = first.z;
    axes.right.y = second.x;
    axes.up.y = second.y;
    axes.forward.y = second.z;
    axes.right.z = third.x;
    axes.up.z = third.y;
    axes.forward.z = third.z;
    colors.right.x = 0.0f;
    colors.right.y = 0.0f;
    colors.right.z = 0.0f;
    colors.right.w = 0.0f;
    colors.up.x = 0.0f;
    colors.up.y = 0.0f;
    colors.up.z = 0.0f;
    colors.up.w = 0.0f;
    colors.forward.x = 0.0f;
    colors.forward.y = 0.0f;
    colors.forward.z = 0.0f;
    colors.forward.w = 0.0f;
    colors.position.x = 128.0f;
    colors.position.y = 128.0f;
    colors.position.z = 128.0f;
    colors.position.w = 64.0f;
    list = lists->list;
    List_AddWords(list, 0x15, &axes, 3);
    List_AddWords(list, 0x18, &colors, 4);
    Clear(&ambient);
    ambient.w = 1.0f;
    direct = D_001D8EF8;
    tint = D_001D8F08;
    SendVector(list, 0x6C01001C, &ambient);
    SendVector(list, 0x6C01001D, &direct);
    SendVector(list, 0x6C01001B, &tint);
    func_08FBE8(10);
    func_08FE90(0, 2, 3, 0, 0);
    u = fmodf(D_001BE3BC / 10.0f / D_001BE3C8 + cosf(D_001BE3BC / 10.0f / D_001BE3CC), 1.0f);
    v = fmodf(D_001BE3BC / 10.0f / D_001BE3D0 + sinf(D_001BE3BC / 10.0f / D_001BE3D4), 1.0f);
    func_085408(mesh->material, 0, 1, 0);
    Gum_MatrixMode(2);
    Gum_PushMatrix();
    table = mesh->table;
    unit.x = table->parts[0].scale * 0.01f;
    unit.y = table->parts[0].scale * 0.01f;
    unit.z = table->parts[0].scale * 0.01f;
    func_08FD68(1.0f, 1.0f);
    func_08FE40(u, v);
    func_08FD88();
    List_SetClamp(lists->list, 0, 0);
    Gum_DirtyAllMatrices();
    for (x = centerX - 3; x < centerX + 3; x++) {
        for (z = centerZ - 3; z < centerZ + 3; z++) {
            Vec3 place;
            Matrix world;
            Part *part;
            u32 far;
            u32 i;

            place.x = D_001BE3B8 * D_001BE3B4 * ((float)x + cosf(D_001BE3C0 / 40.0f) * 0.0f);
            place.y = object->matrix.position.y;
            place.z = D_001BE3B8 * D_001BE3B4 * ((float)z + sinf(D_001BE3BC / 50.0f) * 0.0f);
            Set3(&sphere, place.x, place.y, place.z);
            far = IsFar(x - centerX, z - centerZ);
            if (!far)
                func_090F68(0x14);
            else
                func_090F68(0x12);
            place.y -= (float)far * 0.5f;
            if (!func_06E538(&sphere))
                continue;
            SetScale(&world, size.x, size.y, size.z);
            Move(&world.position, &place);
            part = &table->parts[far];
            Gum_LoadMatrix(&world);
            Gum_Scale(&unit);
            Gum_UpdateMatrix();
            func_090E90();
            for (i = 0; i < part->count; i++) {
                Block *block = &part->blocks[i];

                List_AddReference(lists->list, block->data, block->bytes >> 4);
            }
        }
    }
    Gum_PopMatrix();
}
