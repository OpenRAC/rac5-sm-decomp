/* RAC5 role
 * Symbol: func_085D60
 * Name: DrawTintedMesh
 * Kind: descriptive
 * Subsystem: Renderer / Mesh
 * Confidence: high
 * Behavior: Draws a mesh, looked up by its id, with a uniform scale from its
 *   geometry and one tint color. It multiplies the scale into the given
 *   transform, loads the result as the current matrix, sets blending, alpha
 *   test and texture state and uploads three vector constants, the last one
 *   being the color divided by 255. Then it activates the material of every
 *   group and appends the packets of the parts whose bit is set in the given
 *   mask to the display list. Meshes of another kind than 0x10000000 are
 *   skipped.
 * Evidence: func_0850E8 is the body named GDEMESH_GetMesh, func_0A0690 and
 *   func_0A06B0 are the graphics Enable and Disable, func_0A1A88 is
 *   SYSTEM_ActivateMicrocode and func_093DE0 activates a material slot.
 *   MatrixMode, LoadMatrix and UpdateMatrix keep their names. What the byte
 *   D_0020EF1C signals to other code and what the mask bits select beyond
 *   parts is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x085D60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x085D60 */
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
extern Matrix D_00230CC0;
extern Vec4 D_00228C40;
extern float D_0020E9DC;
extern unsigned char D_0020EF1C;

extern void func_08C930(unsigned int color);
extern void dlib_displist_set_blend_state(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void dlib_displist_add_ref(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern Mesh *func_0850E8(unsigned int id);
extern int func_0A1A88(int microcode);
extern void func_0A0690(int a);
extern void func_0A06B0(int a);
extern void func_123310(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_0A0800(int a, int b);
extern void func_0A0808(int a, int b);
extern void func_0A0810(int a, int b);
extern void func_0A0928(int a, int b, int c);
extern void func_0A0948(int a, int b, int c, int d, int e);
extern void func_0A0820(float u, float v);
extern void func_0A08F8(float u, float v);
extern void func_0A0840(void);
extern void func_0A19B0(void);
extern int func_093DE0(Material *material, unsigned int slot, unsigned int frame, int uploadColor);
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

void func_085D60(const Matrix *transform, unsigned int id, unsigned int color, unsigned int bones)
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

    func_08C930(color);
    lists = &db_dlist;
    dlib_displist_set_blend_state(lists->current, 0x44);
    if (id == 0xFFFFFFFF)
        return;
    mesh = func_0850E8(id);
    func_0A1A88(5);
    if (mesh == 0)
        return;
    if (mesh->kind != 0x10000000)
        return;
    D_0020EF1C = 1;
    func_0A0690(8);
    geometry = mesh->geometry;
    scale = D_00230CC0;
    SetScale(&scale, geometry->scale);
    func_123310(&world, &scale, transform);
    D_0020E9DC = world.m[0];
    MatrixMode(2);
    LoadMatrix(&world);
    UpdateMatrix();
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0xF, 0xFF);
    func_0A0948(0, 2, 3, 0, 0);
    func_0A0690(1);
    func_0A0820(1.0f, 1.0f);
    func_0A08F8(0.0f, 0.0f);
    func_0A0840();
    memset(&offset, 0, 16);
    tint = D_00228C40;
    tint.x = (float)(color & 0xFF) / 255.0f;
    tint.y = (float)((color >> 8) & 0xFF) / 255.0f;
    tint.z = (float)((color >> 16) & 0xFF) / 255.0f;
    tint.w = (float)((color >> 24) & 0xFF) / 255.0f;
    Upload(lists->current, 0x6C010019, &offset);
    Upload(lists->current, 0x6C01001A, &offset);
    Upload(lists->current, 0x6C01001B, &tint);
    func_0A19B0();
    for (i = 0; i < geometry->count; i++) {
        Group *group = &geometry->groups[i];

        func_093DE0(&mesh->materials[group->material], 0, 1, 0);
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
    func_0A06B0(4);
    func_0A06B0(9);
    D_0020EF1C = 0;
}
