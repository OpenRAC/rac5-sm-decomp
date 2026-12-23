/* RAC5 role
 * Symbol: func_083E88
 * Name: DrawStaticMesh
 * Kind: descriptive
 * Subsystem: Rendering / Static mesh
 * Confidence: high
 * Behavior: Draws one static mesh by its identifier. It loads the scaled
 *   matrix, walks every material group of the requested pass and every layer
 *   of the material, tests each selected packet against the view and queues
 *   the visible ones in the display list. Up to 32 packets near the point
 *   D_001E5648 are kept and, when the highlight argument is set, queued a
 *   second time with the highlight texture matrix. It returns nothing and does
 *   nothing when the identifier is -1 or the mesh is missing.
 * Evidence: func_082BE8 returns the mesh and its kind must be 0x10000000,
 *   func_078AE8 classifies the sphere of a packet, func_0918A8 binds a
 *   material layer, and func_08CA78 draws the extra blocks of a part. The
 *   purpose of the counter D_001E55D0 and of the switches D_001E55C8 and
 *   D_001E55C9 is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x083E88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x083E88 */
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
extern Matrix D_00206CC0;
extern unsigned int D_001E55BC;
extern bool D_001E55C8;
extern bool D_001E55C9;
extern int D_001E55D0;
extern float D_001E561C;
extern Vec3 D_001E5648;
extern float D_001E56DC;
extern bool D_001E5C1C;

extern void *memset(void *p, int c, unsigned int n);
extern int func_078AE8(Sphere *sphere);
extern Mesh *func_082BE8(unsigned int id);
extern void func_08A3F8(unsigned int color);
extern void func_08A638(int a, int b, int c, int d);
extern void func_08C658(Matrix *matrix);
extern void func_08CA78(const Matrix *matrix, Block *block, unsigned char a, unsigned char b, unsigned char c);
extern int func_0918A8(Material *material, unsigned int layer, unsigned int frame, int uploadColor);
extern void func_09EEC0(int state);
extern void func_09EEE0(int state);
extern int func_09EF08(int state);
extern void func_09F038(int a, int b);
extern void func_09F040(int a, int b);
extern void func_09F048(int a, int b);
extern void func_09F058(float u, float v);
extern void func_09F160(int a, int b, int c);
extern void func_09F188(int a, int b, int c, int d, int e);
extern void func_0A01F0(void);
extern int func_0A02C8(int program);
extern void func_0A05B0(int enable, int reference, int mode);
extern void func_0A0A28(int enable);
extern void func_0A0B18(int enable);
extern void func_0A3E18(int alpha);
extern void func_120DF0(Matrix *out, const Matrix *a, const Matrix *b);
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

extern "C" void func_083E88(const Matrix *transform, unsigned int id, unsigned int bones, int clip, int highlight, int pass,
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

    func_0A02C8(5);
    List_SetBlend(lists->list, 0x44);
    D_001E55BC = 0xFF0000FF;
    if (D_001E55C9)
        highlight = 0;
    func_0A3E18(0xFF);
    func_08A3F8(color);
    if (id == 0xFFFFFFFF)
        return;
    mesh = func_082BE8(id);
    if (mesh == 0)
        return;
    if (mesh->kind != 0x10000000)
        return;
    D_001E5C1C = true;
    func_09EEC0(8);
    geometry = mesh->geometry;
    faded = false;
    scale = D_00206CC0;
    SetScale(&scale, geometry->scale);
    func_120DF0(&world, &scale, transform);
    D_001E56DC = world.m[0];
    Gum_MatrixMode(2);
    Gum_LoadMatrix(&world);
    Gum_UpdateMatrix();
    func_09F038(1, 1);
    func_09F040(0, 1);
    func_09F048(0, 0);
    func_09EEE0(10);
    func_09EEC0(9);
    func_09EEC0(4);
    func_09EEC0(0);
    func_09F160(6, 0xF, 0xFF);
    func_09F188(0, 2, 3, 0, 0);
    func_09EEC0(1);
    func_0A05B0(1, 0, 5);
    Clear(&offset);
    SendVector(lists->list, 0x6C010019, &offset);
    SendVector(lists->list, 0x6C01001A, &offset);
    func_0A01F0();
    for (unsigned int i = 0; i < geometry->count; i++) {
        Group *group = &geometry->groups[i];
        Material *material = &mesh->materials[group->material];

        if (InPass(material, pass)) {
            for (unsigned int layer = 0; layer < material->layers; layer++) {
                func_0918A8(material, layer, 0, 0);
                if (material->flags & 4) {
                    if (!faded) {
                        func_08A3F8(color & 0xFCFFFFFF);
                        faded = true;
                    }
                } else if (faded) {
                    faded = false;
                    func_08A3F8(color);
                }
                if (layer == 0) {
                    func_09F058(1.0f, 1.0f);
                    func_09EEE0(10);
                }
                for (unsigned int j = 0; j < group->count; j++) {
                    Part *part = &group->parts[j];

                    if ((1 << part->bone) & bones) {
                        for (unsigned int k = 0; k < part->count; k++) {
                            Packet *packet = &part->packets[k];
                            int visible = func_078AE8(&packet->sphere);

                            if (IsNear(*packet, D_001E5648, 6.0f))
                                visible = 3;
                            D_001E55D0++;
                            if (D_001E55C8 && visible == 3)
                                visible = 2;
                            if (visible) {
                                func_08A638((int)&packet->sphere, 0, 0, 0);
                                func_0A01F0();
                                if (visible == 3 && clip) {
                                    if (g_bTryFastStaticMesh)
                                        func_0A02C8(5);
                                    List_AddReference(lists->list, packet->data, packet->size >> 4);
                                    if (highlight && !(material->flags & 0x1C) && material->kind != 1 &&
                                        IsNear(*packet, D_001E5648, 1.0f) && nearCount < 32) {
                                        nearData[nearCount] = packet->data;
                                        nearSize[nearCount] = packet->size >> 4;
                                        nearCount++;
                                    }
                                } else {
                                    if (g_bTryFastStaticMesh)
                                        func_0A02C8(4);
                                    List_AddReference(lists->list, packet->data, packet->size >> 4);
                                    if (highlight && !(material->flags & 0x1C) && material->kind != 1 &&
                                        IsNear(*packet, D_001E5648, 1.0f) && nearCount < 32) {
                                        nearData[nearCount] = packet->data;
                                        nearSize[nearCount] = packet->size >> 4;
                                        nearCount++;
                                    }
                                }
                            }
                        }
                        for (unsigned int k = 0; k < part->blockCount; k++)
                            func_08CA78(transform, &part->blocks[k], 0, 0, 0xFF);
                    }
                }
            }
        }
    }
    state6 = func_09EF08(6);
    func_09EEE0(6);
    state7 = func_09EF08(7);
    func_09EEE0(7);
    if (highlight) {
        func_0A0B18(0);
        func_0A02C8(6);
        func_08C658(&world);
        func_0A05B0(1, 0, 5);
        List_SetBlend(lists->list, 0x44);
        EndBlock(lists->list);
        Clear(&tint);
        tint.x = 1.0f;
        tint.y = 1.0f;
        tint.z = 1.0f;
        tint.w = D_001E561C;
        constant = tint;
        SendVector(lists->list, 0x6C01001B, &constant);
        Gum_MatrixMode(3);
        Gum_StoreMatrix(&texture);
        EndBlock(lists->list);
        SendMatrix(lists->list, 0x6C040032, &texture);
        EndBlock(lists->list);
        func_0A01F0();
        func_0A0A28(0);
        EndBlock(lists->list);
        for (unsigned int i = 0; i < nearCount; i++)
            List_AddReference(lists->list, nearData[i], nearSize[i]);
        EndBlock(lists->list);
        func_0A0A28(1);
        Gum_MatrixMode(3);
        Gum_LoadIdentity();
    }
    if (state6)
        func_09EEC0(6);
    if (state7)
        func_09EEC0(7);
    func_09EEE0(4);
    func_09EEE0(9);
    List_SetClamp(lists->list, false, false);
    List_SetBlend(lists->list, 0x44);
    D_001E5C1C = false;
}
