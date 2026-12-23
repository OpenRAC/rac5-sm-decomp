/* RAC5 role
 * Symbol: func_086388
 * Name: DrawStaticMesh
 * Kind: descriptive
 * Subsystem: Rendering / Static mesh
 * Confidence: high
 * Behavior: Draws one static mesh by its identifier. It loads the scaled
 *   matrix, walks every material group of the requested pass and every layer
 *   of the material, tests each selected packet against the view and queues
 *   the visible ones in the display list. Up to 32 packets near the point
 *   D_0020E948 are kept and, when the highlight argument is set, queued a
 *   second time with the highlight texture matrix. It returns nothing and does
 *   nothing when the identifier is -1 or the mesh is missing.
 * Evidence: func_0850E8 returns the mesh and its kind must be 0x10000000,
 *   func_07B258 classifies the sphere of a packet, func_093DE0 binds a
 *   material layer, and func_08EFB0 draws the extra blocks of a part. The
 *   purpose of the counter D_0020E8D0 and of the switches D_0020E8C8 and
 *   D_0020E8C9 is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x086388; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x086388 */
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
extern Matrix D_00230CC0;
extern unsigned int D_0020E8BC;
extern bool D_0020E8C8;
extern bool D_0020E8C9;
extern int D_0020E8D0;
extern float D_0020E91C;
extern Vec3 D_0020E948;
extern float D_0020E9DC;
extern bool D_0020EF1C;

extern void *memset(void *p, int c, unsigned int n);
extern int func_07B258(Sphere *sphere);
extern Mesh *func_0850E8(unsigned int id);
extern void func_08C930(unsigned int color);
extern void func_08CB70(int a, int b, int c, int d);
extern void func_08EB90(Matrix *matrix);
extern void func_08EFB0(const Matrix *matrix, Block *block, unsigned char a, unsigned char b, unsigned char c);
extern int func_093DE0(Material *material, unsigned int layer, unsigned int frame, int uploadColor);
extern void func_0A0690(int state);
extern void func_0A06B0(int state);
extern int func_0A06D8(int state);
extern void func_0A0800(int a, int b);
extern void func_0A0808(int a, int b);
extern void func_0A0810(int a, int b);
extern void func_0A0820(float u, float v);
extern void func_0A0928(int a, int b, int c);
extern void func_0A0948(int a, int b, int c, int d, int e);
extern void func_0A19B0(void);
extern int func_0A1A88(int program);
extern void func_0A1D70(int enable, int reference, int mode);
extern void func_0A21E8(int enable);
extern void func_0A22D8(int enable);
extern void func_0A55D8(int alpha);
extern void func_123310(Matrix *out, const Matrix *a, const Matrix *b);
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

extern "C" void func_086388(const Matrix *transform, unsigned int id, unsigned int bones, int clip, int highlight, int pass,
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

    func_0A1A88(5);
    List_SetBlend(lists->list, 0x44);
    D_0020E8BC = 0xFF0000FF;
    if (D_0020E8C9)
        highlight = 0;
    func_0A55D8(0xFF);
    func_08C930(color);
    if (id == 0xFFFFFFFF)
        return;
    mesh = func_0850E8(id);
    if (mesh == 0)
        return;
    if (mesh->kind != 0x10000000)
        return;
    D_0020EF1C = true;
    func_0A0690(8);
    geometry = mesh->geometry;
    faded = false;
    scale = D_00230CC0;
    SetScale(&scale, geometry->scale);
    func_123310(&world, &scale, transform);
    D_0020E9DC = world.m[0];
    Gum_MatrixMode(2);
    Gum_LoadMatrix(&world);
    Gum_UpdateMatrix();
    func_0A0800(1, 1);
    func_0A0808(0, 1);
    func_0A0810(0, 0);
    func_0A06B0(10);
    func_0A0690(9);
    func_0A0690(4);
    func_0A0690(0);
    func_0A0928(6, 0xF, 0xFF);
    func_0A0948(0, 2, 3, 0, 0);
    func_0A0690(1);
    func_0A1D70(1, 0, 5);
    Clear(&offset);
    SendVector(lists->list, 0x6C010019, &offset);
    SendVector(lists->list, 0x6C01001A, &offset);
    func_0A19B0();
    for (unsigned int i = 0; i < geometry->count; i++) {
        Group *group = &geometry->groups[i];
        Material *material = &mesh->materials[group->material];

        if (InPass(material, pass)) {
            for (unsigned int layer = 0; layer < material->layers; layer++) {
                func_093DE0(material, layer, 0, 0);
                if (material->flags & 4) {
                    if (!faded) {
                        func_08C930(color & 0xFCFFFFFF);
                        faded = true;
                    }
                } else if (faded) {
                    faded = false;
                    func_08C930(color);
                }
                if (layer == 0) {
                    func_0A0820(1.0f, 1.0f);
                    func_0A06B0(10);
                }
                for (unsigned int j = 0; j < group->count; j++) {
                    Part *part = &group->parts[j];

                    if ((1 << part->bone) & bones) {
                        for (unsigned int k = 0; k < part->count; k++) {
                            Packet *packet = &part->packets[k];
                            int visible = func_07B258(&packet->sphere);

                            if (IsNear(*packet, D_0020E948, 6.0f))
                                visible = 3;
                            D_0020E8D0++;
                            if (D_0020E8C8 && visible == 3)
                                visible = 2;
                            if (visible) {
                                func_08CB70((int)&packet->sphere, 0, 0, 0);
                                func_0A19B0();
                                if (visible == 3 && clip) {
                                    if (g_bTryFastStaticMesh)
                                        func_0A1A88(5);
                                    List_AddReference(lists->list, packet->data, packet->size >> 4);
                                    if (highlight && !(material->flags & 0x1C) && material->kind != 1 &&
                                        IsNear(*packet, D_0020E948, 1.0f) && nearCount < 32) {
                                        nearData[nearCount] = packet->data;
                                        nearSize[nearCount] = packet->size >> 4;
                                        nearCount++;
                                    }
                                } else {
                                    if (g_bTryFastStaticMesh)
                                        func_0A1A88(4);
                                    List_AddReference(lists->list, packet->data, packet->size >> 4);
                                    if (highlight && !(material->flags & 0x1C) && material->kind != 1 &&
                                        IsNear(*packet, D_0020E948, 1.0f) && nearCount < 32) {
                                        nearData[nearCount] = packet->data;
                                        nearSize[nearCount] = packet->size >> 4;
                                        nearCount++;
                                    }
                                }
                            }
                        }
                        for (unsigned int k = 0; k < part->blockCount; k++)
                            func_08EFB0(transform, &part->blocks[k], 0, 0, 0xFF);
                    }
                }
            }
        }
    }
    state6 = func_0A06D8(6);
    func_0A06B0(6);
    state7 = func_0A06D8(7);
    func_0A06B0(7);
    if (highlight) {
        func_0A22D8(0);
        func_0A1A88(6);
        func_08EB90(&world);
        func_0A1D70(1, 0, 5);
        List_SetBlend(lists->list, 0x44);
        EndBlock(lists->list);
        Clear(&tint);
        tint.x = 1.0f;
        tint.y = 1.0f;
        tint.z = 1.0f;
        tint.w = D_0020E91C;
        constant = tint;
        SendVector(lists->list, 0x6C01001B, &constant);
        Gum_MatrixMode(3);
        Gum_StoreMatrix(&texture);
        EndBlock(lists->list);
        SendMatrix(lists->list, 0x6C040032, &texture);
        EndBlock(lists->list);
        func_0A19B0();
        func_0A21E8(0);
        EndBlock(lists->list);
        for (unsigned int i = 0; i < nearCount; i++)
            List_AddReference(lists->list, nearData[i], nearSize[i]);
        EndBlock(lists->list);
        func_0A21E8(1);
        Gum_MatrixMode(3);
        Gum_LoadIdentity();
    }
    if (state6)
        func_0A0690(6);
    if (state7)
        func_0A0690(7);
    func_0A06B0(4);
    func_0A06B0(9);
    List_SetClamp(lists->list, false, false);
    List_SetBlend(lists->list, 0x44);
    D_0020EF1C = false;
}
