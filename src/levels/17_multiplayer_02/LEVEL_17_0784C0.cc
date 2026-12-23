/* RAC5 role
 * Symbol: func_0784C0
 * Name: DrawStaticMesh
 * Kind: descriptive
 * Subsystem: Rendering / Static mesh
 * Confidence: high
 * Behavior: Draws one static mesh by its identifier. It loads the scaled
 *   matrix, walks every material group of the requested pass and every layer
 *   of the material, tests each selected packet against the view and queues
 *   the visible ones in the display list. Up to 32 packets near the point
 *   D_001978F8 are kept and, when the highlight argument is set, queued a
 *   second time with the highlight texture matrix. It returns nothing and does
 *   nothing when the identifier is -1 or the mesh is missing.
 * Evidence: func_077788 returns the mesh and its kind must be 0x10000000,
 *   func_06EC28 classifies the sphere of a packet, func_085E48 binds a
 *   material layer, and func_080FD0 draws the extra blocks of a part. The
 *   purpose of the counter D_00197880 and of the switches D_00197878 and
 *   D_00197879 is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0784C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0784C0 */
typedef unsigned int qword __attribute__((mode(TI)));

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix {
    float m[16];
};

struct Sphere {
    Vec3 center;
    float radius;
};

struct Tag {
    int word[4];
};

struct DisplayList {
    int pad00;
    char *next;
    char *tag;
};

struct DisplayDouble {
    char pad00[0x54];
    DisplayList *list;
};

struct Material {
    char pad00[0x68];
    unsigned int flags;
    unsigned int layers;
    char pad70[0x35];
    unsigned char kind;
    char padA6[0x52];
};

struct Packet {
    unsigned short h00;
    unsigned short size;
    void *data;
    Sphere sphere;
};

struct Block {
    char data[0x20];
};

struct Part {
    unsigned short bone;
    unsigned short count;
    Packet *packets;
    unsigned short blockCount;
    Block *blocks;
};

struct Group {
    unsigned short material;
    unsigned short count;
    Part *parts;
};

struct Geometry {
    int w00;
    float scale;
    char pad08[8];
    unsigned int count;
    Group *groups;
};

struct Mesh {
    int w00;
    unsigned int kind;
    int w08;
    Material *materials;
    char pad10[0xC];
    Geometry *geometry;
};

extern "C" {
extern DisplayDouble db_dlist;
extern Tag g_cntTag;
extern bool g_bTryFastStaticMesh;
extern Matrix D_001C0100;
extern unsigned int D_0019786C;
extern bool D_00197878;
extern bool D_00197879;
extern int D_00197880;
extern float D_001978CC;
extern Vec3 D_001978F8;
extern float D_0019798C;
extern bool D_00197E6C;

extern void *memset(void *p, int c, unsigned int n);
extern int func_06EC28(Sphere *sphere);
extern Mesh *func_077788(unsigned int id);
extern void func_07E950(unsigned int color);
extern void func_07EB90(int a, int b, int c, int d);
extern void func_080BB0(Matrix *matrix);
extern void func_080FD0(const Matrix *matrix, Block *block, unsigned char a, unsigned char b, unsigned char c);
extern int func_085E48(Material *material, unsigned int layer, unsigned int frame, int uploadColor);
extern void func_08F0C0(int state);
extern void func_08F0E0(int state);
extern int func_08F108(int state);
extern void func_08F240(int a, int b);
extern void func_08F248(int a, int b);
extern void func_08F250(int a, int b);
extern void func_08F260(float u, float v);
extern void func_08F368(int a, int b, int c);
extern void func_08F388(int a, int b, int c, int d, int e);
extern void func_090388(void);
extern int func_090460(int program);
extern void func_090748(int enable, int reference, int mode);
extern void func_090BC0(int enable);
extern void func_090CB0(int enable);
extern void func_093EC0(int alpha);
extern void func_103388(Matrix *out, const Matrix *a, const Matrix *b);
}

extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(const Matrix *matrix) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_StoreMatrix(Matrix *matrix) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void List_SetBlend(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void List_SetClamp(DisplayList *list, bool u, bool v) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern void List_AddReference(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");

static inline float Square(float x)
{
    return x * x;
}

static inline float DistanceSquared(const Vec3 &a, const Vec3 &b)
{
    return Square(a.x - b.x) + Square(a.y - b.y) + Square(a.z - b.z);
}

static inline bool IsNear(const Packet &packet, const Vec3 &point, float margin)
{
    return DistanceSquared(packet.sphere.center, point) < Square(packet.sphere.radius + margin);
}

static inline int InPass(const Material *material, int pass)
{
    if (material->kind < 2) {
        if (pass)
            return 1;
        return 0;
    }
    if (pass)
        return 0;
    return 1;
}

static inline void SetScale(Matrix *m, float scale)
{
    m->m[0] = scale;
    m->m[5] = scale;
    m->m[10] = scale;
}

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
    *(qword *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(qword *)(list->next + 0x10) = *(qword *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void SendMatrix(DisplayList *list, unsigned int command, Matrix *m)
{
    *(Tag *)list->tag = g_cntTag;
    *(qword *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(qword *)(list->next + 0x10) = *(qword *)&m->m[0];
    *(qword *)(list->next + 0x20) = *(qword *)&m->m[4];
    *(qword *)(list->next + 0x30) = *(qword *)&m->m[8];
    *(qword *)(list->next + 0x40) = *(qword *)&m->m[12];
    *(unsigned short *)list->tag = 5;
    list->next += 0x50;
    list->tag = list->next;
    list->next += 0x10;
}

extern "C" void func_0784C0(const Matrix *transform, unsigned int id, unsigned int bones, int clip, int highlight, int pass,
                            unsigned int color)
{
    void *nearData[32];
    unsigned int nearSize[32];
    Matrix scale;
    Matrix world;
    Vec4 offset;
    Vec4 constant;
    Vec4 tint;
    Matrix texture;
    DisplayDouble *lists = &db_dlist;
    unsigned int nearCount = 0;
    Mesh *mesh;
    Geometry *geometry;
    bool faded;
    bool state6;
    bool state7;

    func_090460(5);
    List_SetBlend(lists->list, 0x44);
    D_0019786C = 0xFF0000FF;
    if (D_00197879)
        highlight = 0;
    func_093EC0(0xFF);
    func_07E950(color);
    if (id == 0xFFFFFFFF)
        return;
    mesh = func_077788(id);
    if (mesh == 0)
        return;
    if (mesh->kind != 0x10000000)
        return;
    D_00197E6C = true;
    func_08F0C0(8);
    geometry = mesh->geometry;
    faded = false;
    scale = D_001C0100;
    SetScale(&scale, geometry->scale);
    func_103388(&world, &scale, transform);
    D_0019798C = world.m[0];
    Gum_MatrixMode(2);
    Gum_LoadMatrix(&world);
    Gum_UpdateMatrix();
    func_08F240(1, 1);
    func_08F248(0, 1);
    func_08F250(0, 0);
    func_08F0E0(10);
    func_08F0C0(9);
    func_08F0C0(4);
    func_08F0C0(0);
    func_08F368(6, 0xF, 0xFF);
    func_08F388(0, 2, 3, 0, 0);
    func_08F0C0(1);
    func_090748(1, 0, 5);
    Clear(&offset);
    SendVector(lists->list, 0x6C010019, &offset);
    SendVector(lists->list, 0x6C01001A, &offset);
    func_090388();
    for (unsigned int i = 0; i < geometry->count; i++) {
        Group *group = &geometry->groups[i];
        Material *material = &mesh->materials[group->material];

        if (InPass(material, pass)) {
            for (unsigned int layer = 0; layer < material->layers; layer++) {
                func_085E48(material, layer, 0, 0);
                if (material->flags & 4) {
                    if (!faded) {
                        func_07E950(color & 0xFCFFFFFF);
                        faded = true;
                    }
                } else if (faded) {
                    faded = false;
                    func_07E950(color);
                }
                if (layer == 0) {
                    func_08F260(1.0f, 1.0f);
                    func_08F0E0(10);
                }
                for (unsigned int j = 0; j < group->count; j++) {
                    Part *part = &group->parts[j];

                    if ((1 << part->bone) & bones) {
                        for (unsigned int k = 0; k < part->count; k++) {
                            Packet *packet = &part->packets[k];
                            int visible = func_06EC28(&packet->sphere);

                            if (IsNear(*packet, D_001978F8, 6.0f))
                                visible = 3;
                            D_00197880++;
                            if (D_00197878 && visible == 3)
                                visible = 2;
                            if (visible) {
                                func_07EB90((int)&packet->sphere, 0, 0, 0);
                                func_090388();
                                if (visible == 3 && clip) {
                                    if (g_bTryFastStaticMesh)
                                        func_090460(5);
                                    List_AddReference(lists->list, packet->data, packet->size >> 4);
                                    if (highlight && !(material->flags & 0x1C) && material->kind != 1 &&
                                        IsNear(*packet, D_001978F8, 1.0f) && nearCount < 32) {
                                        nearData[nearCount] = packet->data;
                                        nearSize[nearCount] = packet->size >> 4;
                                        nearCount++;
                                    }
                                } else {
                                    if (g_bTryFastStaticMesh)
                                        func_090460(4);
                                    List_AddReference(lists->list, packet->data, packet->size >> 4);
                                    if (highlight && !(material->flags & 0x1C) && material->kind != 1 &&
                                        IsNear(*packet, D_001978F8, 1.0f) && nearCount < 32) {
                                        nearData[nearCount] = packet->data;
                                        nearSize[nearCount] = packet->size >> 4;
                                        nearCount++;
                                    }
                                }
                            }
                        }
                        for (unsigned int k = 0; k < part->blockCount; k++)
                            func_080FD0(transform, &part->blocks[k], 0, 0, 0xFF);
                    }
                }
            }
        }
    }
    state6 = func_08F108(6);
    func_08F0E0(6);
    state7 = func_08F108(7);
    func_08F0E0(7);
    if (highlight) {
        func_090CB0(0);
        func_090460(6);
        func_080BB0(&world);
        func_090748(1, 0, 5);
        List_SetBlend(lists->list, 0x44);
        EndBlock(lists->list);
        Clear(&tint);
        tint.x = 1.0f;
        tint.y = 1.0f;
        tint.z = 1.0f;
        tint.w = D_001978CC;
        constant = tint;
        SendVector(lists->list, 0x6C01001B, &constant);
        Gum_MatrixMode(3);
        Gum_StoreMatrix(&texture);
        EndBlock(lists->list);
        SendMatrix(lists->list, 0x6C040032, &texture);
        EndBlock(lists->list);
        func_090388();
        func_090BC0(0);
        EndBlock(lists->list);
        for (unsigned int i = 0; i < nearCount; i++)
            List_AddReference(lists->list, nearData[i], nearSize[i]);
        EndBlock(lists->list);
        func_090BC0(1);
        Gum_MatrixMode(3);
        Gum_LoadIdentity();
    }
    if (state6)
        func_08F0C0(6);
    if (state7)
        func_08F0C0(7);
    func_08F0E0(4);
    func_08F0E0(9);
    List_SetClamp(lists->list, false, false);
    List_SetBlend(lists->list, 0x44);
    D_00197E6C = false;
}
