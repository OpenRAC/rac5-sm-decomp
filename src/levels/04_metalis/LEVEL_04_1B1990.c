/* RAC5 role
 * Symbol: func_1B1990
 * Name: DrawMorphMesh
 * Kind: inferred
 * Subsystem: Moby / Mesh drawing
 * Confidence: high
 * Behavior: Draws a mesh whose vertices are pushed along their normals by
 *   one signed offset per vertex. It copies the vertices to fast memory, moves
 *   them, and fades their color to zero with a factor taken from a table by
 *   the size of the offset. It then computes the face normals and the averaged
 *   vertex normals again, sets the render state and queues every strip of the
 *   mesh. It draws nothing for other model types or for meshes larger than 16
 *   KiB of vertices.
 * Evidence: func_1B1558 is the strip routine and reads the same 28-byte
 *   vertices at 0x70000000. The two offset arrays of 0x3E0 bytes are chosen by
 *   the low bit of a counter in the morph state, which shows double buffering.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1B1990; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1B1990 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix {
    float m[4][4];
} Matrix;

typedef struct Tag {
    int word[4];
} Tag;

typedef union PacketTag {
    u128 all;
    Tag tag;
} PacketTag;

typedef struct DisplayList {
    int pad00;
    unsigned int *next;
    char *tag;
} DisplayList;

typedef struct DisplayDouble {
    char pad00[0x54];
    DisplayList *list;
} DisplayDouble;

typedef struct Vertex {
    unsigned int color;
    Vec3 normal;
    Vec3 position;
} Vertex;

typedef struct FaceGroup {
    unsigned short count;
    unsigned short faces[7];
} FaceGroup;

typedef struct Mesh {
    char pad_00[0x10];
    int texture;
    char pad_14[0x24 - 0x14];
    unsigned int vertex_count;
    char pad_28[4];
    FaceGroup *groups;
    Vertex *vertices;
    unsigned int face_count;
    unsigned int *faces;
    Vec3 *face_normals;
    unsigned int strip_count;
    unsigned short *strips;
} Mesh;

typedef struct Texture {
    char data[0xF8];
} Texture;

typedef struct Model {
    char pad_00[4];
    int type;
    char pad_08[4];
    Texture *textures;
    char pad_10[0x1C - 0x10];
    Mesh *mesh;
} Model;

typedef struct MorphState {
    short offsets[2][496];
    unsigned int current;
    char pad_7C4[0x808 - 0x7C4];
    unsigned int color;
} MorphState;

typedef struct Instance {
    Matrix matrix;
    char pad_40[7];
    unsigned char alpha;
    char pad_48[0x58 - 0x48];
    MorphState *morph;
} Instance;

extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern float D_003B1CF8[];
extern float D_0023FCA0[];
extern Tag D_0023FCC0;

extern void *memset(void *to, int value, unsigned int size);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int mode);
extern void LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(const Matrix *matrix);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void DirtyAllMatricies__Q34scee3Psp3Gumv(void);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DisplayList *list, unsigned long state);
extern void func_0A5CA0(int a, int b);
extern void func_0A5D88(float a, float b);
extern void func_0A5CB0(float a, float b);
extern void func_0A5CD0(void);
extern void func_0A7320(int a, int b);
extern void func_0A7678(int a);
extern int func_0972A8(Texture *texture, int b, int c, int d);
extern void func_0A5C28(void);
extern void func_0A5B20(int a);
extern void func_0A5DD8(int a, int b, int c, int d, unsigned int e);
extern void func_0A5C98(int a, int b);
extern void func_0A5B40(int a);
extern void func_0A6E40(void);
extern void func_0A7200(int a, int b, int c);
extern void func_1B1558(unsigned short count, const unsigned short *indices, const Vertex *vertices);

static __inline__ int BlendChannel(unsigned int channel, float keep, float t)
{
    return (int)((float)channel * keep + t * 0.0f);
}

static __inline__ unsigned int FadeColor(unsigned int color, float t)
{
    float keep = 1.0f - t;
    int red = BlendChannel(color & 0xFF, keep, t);
    int green = BlendChannel((color >> 8) & 0xFF, keep, t);
    int blue = BlendChannel((color >> 16) & 0xFF, keep, t);
    int alpha = BlendChannel((color >> 24) & 0xFF, keep, t);

    return alpha << 24 | blue << 16 | green << 8 | red;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - b->y * a->z;
    out->y = a->z * b->x - b->z * a->x;
    out->z = a->x * b->y - b->x * a->y;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void MorphVertices(const Mesh *mesh, Vertex *vertices, const short *offsets, const MorphState *morph)
{
    unsigned int i;

    for (i = 0; i < mesh->vertex_count; i++) {
        int raw;
        int offset;
        float amount;

        vertices[i] = mesh->vertices[i];
        raw = offsets[i];
        offset = raw < 0xFB5 ? raw : 0xFB4;
        if (offset < -0xFB4)
            offset = -0xFB4;
        amount = (float)offset;
        vertices[i].position.x += amount * vertices[i].normal.x * 0.00005f;
        vertices[i].position.y += amount * vertices[i].normal.y * 0.00005f;
        vertices[i].position.z += amount * vertices[i].normal.z * 0.00005f;
        vertices[i].color = FadeColor(morph->color, D_003B1CF8[(short)(offset / 32 + 128)]);
    }
}

static __inline__ void BuildFaceNormals(const Mesh *mesh, const Vertex *vertices)
{
    const unsigned int *face = mesh->faces;
    Vec3 *normal = mesh->face_normals;
    unsigned int i;

    for (i = 0; i < mesh->face_count; i++) {
        Vec3 first;
        Vec3 second;
        Vec3 cross;
        unsigned int packed = *face++;
        const Vertex *a = &vertices[packed & 0x3FF];
        const Vertex *b = &vertices[(packed >> 10) & 0x3FF];
        const Vertex *c = &vertices[(packed >> 20) & 0x3FF];

        Subtract(&first, &a->position, &b->position);
        Subtract(&second, &a->position, &c->position);
        Cross(&cross, &first, &second);
        Scale(normal, &cross, 25.0f);
        normal++;
    }
}

static __inline__ void BuildVertexNormals(const Mesh *mesh, Vertex *vertices)
{
    unsigned int i;

    for (i = 0; i < mesh->vertex_count; i++) {
        Vec3 sum;
        const FaceGroup *group;
        int j;

        memset(&sum, 0, sizeof(sum));
        group = &mesh->groups[i];
        for (j = 0; j < group->count; j++) {
            const Vec3 *normal = &mesh->face_normals[group->faces[j]];

            Add(&sum, &sum, normal);
        }
        {
            Vertex *vertex = &vertices[i];
            float scale = D_0023FCA0[group->count];
            vertex->normal.x = sum.x * scale;
            vertex->normal.y = sum.y * scale;
            vertex->normal.z = sum.z * scale;
        }
    }
}

static __inline__ void SendTag(DisplayList *list)
{
    PacketTag tag;

    tag.tag = D_0023FCC0;
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    list->next[3] = 0x6C010015;
    *(u128 *)(list->next + 4) = tag.all;
    *(unsigned short *)list->tag = 2;
    list->tag = (char *)(list->next + 8);
    list->next += 12;
}

static __inline__ void Flush(DisplayList *list)
{
    unsigned int *next;

    *(Tag *)list->tag = g_cntTag;
    next = list->next;
    next[0] = 0;
    next[1] = 0;
    next[2] = 0;
    next[3] = 0x13000000;
    list->next += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = (char *)list->next;
    list->next += 4;
}

static __inline__ void DrawStrips(const Mesh *mesh)
{
    const unsigned short *strip = mesh->strips;
    unsigned int i;

    for (i = 0; i < mesh->strip_count; i++) {
        unsigned int count = *strip++;

        func_1B1558(count, strip, (const Vertex *)0x70000000);
        strip += count;
    }
}

void func_1B1990(const Instance *instance, const Model *model)
{
    const MorphState *morph = instance->morph;
    const Mesh *mesh;
    const short *offsets;
    Vertex *vertices;
    DisplayDouble *lists;

    if (model->type != 0x10000006)
        return;
    mesh = model->mesh;
    if (mesh == 0)
        return;
    if (mesh->vertex_count * sizeof(Vertex) > 0x4000)
        return;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(2);
    vertices = (Vertex *)0x70000000;
    LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4(&instance->matrix);
    UpdateMatrix__Q34scee3Psp3Gumv();
    func_0A5CA0(0, 0);
    func_0A5D88(0.5f, 0.5f);
    func_0A5CB0(0.5f, 0.5f);
    func_0A5CD0();
    func_0A7320(1, 2);
    func_0A7678(1);
    lists = &db_dlist;
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(lists->list, 0x48);
    offsets = morph->offsets[1];
    if (morph->current & 1)
        offsets = morph->offsets[0];
    func_0972A8(&model->textures[mesh->texture], 0, instance->alpha, 1);
    MorphVertices(mesh, vertices, offsets, morph);
    BuildFaceNormals(mesh, vertices);
    BuildVertexNormals(mesh, vertices);
    ((void (*)(int a))func_0A5C28)(7);
    func_0A5B20(4);
    func_0A5DD8(0, 2, 10, 0, 0xFFFFFFFF);
    func_0A5B20(9);
    func_0A5C98(0, 1);
    func_0A5B40(10);
    DirtyAllMatricies__Q34scee3Psp3Gumv();
    UpdateMatrix__Q34scee3Psp3Gumv();
    func_0A6E40();
    func_0A7200(0, 0x40, 5);
    SendTag(lists->list);
    Flush(lists->list);
    DrawStrips(mesh);
}
