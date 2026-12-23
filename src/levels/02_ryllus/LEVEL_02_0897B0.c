/* RAC5 role
 * Symbol: func_0897B0
 * Name: DrawShrubs
 * Kind: descriptive
 * Subsystem: Renderer / Shrubs
 * Confidence: high
 * Behavior: Draws the shrubs of every group whose category bit is set, when
 *   they lie inside their own range or the global range D_0020B1DC and their
 *   scaled bounding sphere is visible. The last argument selects a pass: 0
 *   draws only the shrubs that are not fading, 1 only those in the last five
 *   units of the range, with an opacity that falls with distance. Up to 16
 *   opaque shrubs inside the given sphere are remembered and drawn again with
 *   the shadow texture matrix. The graphics state is reset at the end.
 * Evidence: The arguments and the two calls in the function at LEVEL_01
 *   0x01B010 agree with SHRUB_DrawShrubs(ScePspFVector3 *, unsigned long,
 *   const Sphere &, SHRUB_RenderType), the name that OpenRAC/rac-sac-decomp
 *   gives to the stub in the same place of the next game. func_08BBC0 is
 *   GDEMESH_GetMesh, func_095630 prepares the shadow matrix, func_0A8618
 *   selects the microcode and func_081D48 tests the sphere against the view.
 *   What the material bits 4, 8 and 0xC select is only known from this code.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0897B0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0897B0 */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    int word[4];
} Tag;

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
    char pad00[0x68];
    unsigned int flags;
    char pad6C[0x39];
    unsigned char noShadow;
    char padA6[0x52];
} Material;

typedef struct {
    char pad00[8];
    float scale;
    float texScale;
    int material;
    char pad14[0x10];
    unsigned int size;
    void *packets;
} Geometry;

typedef struct {
    int pad00;
    unsigned int kind;
    int pad08;
    Material *materials;
    char pad10[0xC];
    Geometry *geometry;
    char pad20[0x18];
    float radius;
} Mesh;

typedef struct {
    int word[2];
} Extra;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec3 position;
    int pad3C[2];
    unsigned int light;
    int pad48[2];
    unsigned char range;
    unsigned char extraCount;
    unsigned char category;
    unsigned char flags;
    Extra extras[1];
} Shrub;

typedef struct {
    int pad00;
    unsigned int mesh;
    int pad08[2];
    Shrub *shrubs;
    unsigned int count;
} Group;

typedef struct {
    char pad00[0x14];
    Group *groups;
    unsigned int count;
} World;

extern World *D_0021BD50;
extern Matrix D_0022CD40;
extern float D_0020B1DC;
extern float D_0020B25C;
extern DisplayDouble db_dlist;
extern Tag g_cntTag;

extern void *memset(void *to, int value, int size);
extern float sqrtf(float x);
extern int func_081D48(Sphere *sphere);
extern Mesh *func_08BBC0(unsigned int id);
extern void func_0933D0(unsigned int color);
extern void func_093610(Vec3 *position, int mode, int count, Extra *extras);
extern void func_095630(Matrix *m);
extern int func_09A880(Material *material, unsigned int slot, unsigned int frame, int uploadColor);
extern void func_0A7220(int state);
extern void func_0A7240(int state);
extern void func_0A7320(unsigned int color);
extern void func_0A73A8(int a, int b, int c, int d);
extern void func_0A73B0(float u, float v);
extern void func_0A74C8(int a);
extern void func_0A74D0(int a);
extern void func_0A8540(void);
extern int func_0A8618(int microcode);
extern void func_0A8900(int enable, unsigned int reference, unsigned int mode);
extern void func_0A8A20(int enable, int mode);
extern void func_0A8E68(int enable);
extern void func_0AC168(int alpha);
extern void func_12C1D8(Vec3 *out, Shrub *m, Vec3 *v);
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_LoadMatrix(void *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_Scale(Vec3 *v) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");
extern void Gum_LoadIdentity(void) __asm__("LoadIdentity__Q34scee3Psp3Gumv");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");
extern void List_SetBlend(DisplayList *list, unsigned long state) __asm__("dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl");
extern void List_SetClamp(DisplayList *list, int u, int v) __asm__("dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1");
extern void List_AddRef(DisplayList *list, void *data, int count) __asm__("dlib_displist_add_ref__FP13DLIB_DISPLISTP6QWdatai");
extern void List_AddConstants(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");

static inline float LengthSquared(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

static inline void LengthSq(float *out, float x, float y, float z)
{
    *out = x * x + y * y + z * z;
}

static inline float Min(float a, float b)
{
    return a < b ? a : b;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static inline void SetVec3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline Shrub *Next(Shrub *shrub)
{
    return (Shrub *)((char *)shrub + (shrub->extraCount * 8 + 0x54));
}

static inline int IsOpaque(const Material *material)
{
    return (material->flags & 0xC) == 0;
}

static inline int CastsShadow(const Material *material)
{
    return material->noShadow ^ 1;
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
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = command;
    *(u128 *)(list->next + 0x10) = *(u128 *)v;
    *(unsigned short *)list->tag = 2;
    list->next += 0x20;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void SendTextureMatrix(DisplayList *list, Matrix *m)
{
    *(Tag *)list->tag = g_cntTag;
    *(u128 *)list->next = 0;
    ((unsigned int *)list->next)[3] = 0x6C040032;
    *(u128 *)(list->next + 0x10) = *(u128 *)&m->right;
    *(u128 *)(list->next + 0x20) = *(u128 *)&m->up;
    *(u128 *)(list->next + 0x30) = *(u128 *)&m->front;
    *(u128 *)(list->next + 0x40) = *(u128 *)&m->position;
    *(unsigned short *)list->tag = 5;
    list->next += 0x50;
    list->tag = list->next;
    list->next += 0x10;
}

void func_0897B0(const Vec3 *eye, unsigned int categories, Sphere sphere, int pass)
{
    void *packets[16];
    int sizes[16];
    Matrix matrices[16];
    Matrix identity;
    Matrix lights;
    unsigned int shadowed = 0;
    DisplayDouble *lists;
    DisplayList *list;
    unsigned int lastAlpha;
    unsigned int i;
    unsigned int j;
    float radius2;

    if (D_0021BD50 == 0)
        return;
    func_0A8E68(0);
    func_0A8A20(1, 2);
    identity = D_0022CD40;
    lights = D_0022CD40;
    lists = &db_dlist;
    list = lists->list;
    radius2 = sphere.radius * sphere.radius;
    func_0A74D0(0);
    Gum_MatrixMode(2);
    for (i = 0; i < D_0021BD50->count; i++) {
        Group *group = &D_0021BD50->groups[i];

        if (group->mesh != 0xFFFFFFFF) {
            Mesh *mesh = func_08BBC0(group->mesh);
            Geometry *geometry = mesh->geometry;
            Material *material;
            Shrub *shrub;
            float scale;
            int casts;

            func_0A73B0(geometry->texScale * 0.5f, geometry->texScale * -0.5f);
            scale = geometry->scale * 0.01f;
            if (mesh->kind != 0x10000003)
                return;
            func_09A880(&mesh->materials[mesh->geometry->material], 0, 0, 1);
            lastAlpha = 0;
            material = &mesh->materials[geometry->material];
            casts = IsOpaque(material);
            if (!CastsShadow(material))
                casts = 0;
            if (material->flags & 8) {
                lights.right.x = 0.0f;
                lights.right.y = 0.0f;
                lights.right.z = 0.0f;
                lights.up.x = 0.0f;
                lights.up.y = 0.0f;
                lights.up.z = 0.0f;
                lights.front.x = 0.0f;
                lights.front.y = 0.0f;
                lights.front.z = 0.0f;
                lights.position.x = 255.0f;
                lights.position.y = 255.0f;
                lights.position.z = 255.0f;
                lights.position.w = 128.0f;
                if (material->flags & 4)
                    lights.position.w = 127.0f;
                List_AddConstants(list, 0x18, &lights, 4);
            }
            shrub = group->shrubs;
            for (j = 0; j < group->count; j++) {
                if ((shrub->flags & 1) && ((1 << shrub->category) & categories)) {
                    Vec3 size;
                    Vec3 origin;
                    Sphere bound;
                    Vec4 fade;
                    unsigned int alpha = 0xFF;
                    float distance2 = LengthSquared(shrub->position.x - eye->x, shrub->position.y - eye->y, shrub->position.z - eye->z);
                    float range = Min(shrub->range, D_0020B1DC);

                    if (distance2 <= range * range) {
                        float a, b, c;
                        float stretch;
                        float inverse;
                        float near;
                        int visible;

                        SetVec3(&origin, 0.0f, 0.0f, 0.0f);
                        bound.radius = mesh->radius;
                        func_12C1D8(&bound.center, shrub, &origin);
                        LengthSq(&a, shrub->up.x, shrub->up.y, shrub->up.z);
                        LengthSq(&b, shrub->front.x, shrub->front.y, shrub->front.z);
                        c = LengthSquared(shrub->right.x, shrub->right.y, shrub->right.z);
                        stretch = Sqrt(*Max(Max(&a, &b), &c));
                        bound.radius *= stretch;
                        visible = func_081D48(&bound);
                        inverse = 1.0f / (scale * stretch);
                        if (visible == 0) {
                            shrub = Next(shrub);
                            continue;
                        }
                        if (visible == 3)
                            func_0A8618(0xE);
                        else
                            func_0A8618(0xF);
                        near = range - 5.0f;
                        if (near * near < distance2) {
                            if (pass == 0) {
                                shrub = Next(shrub);
                                continue;
                            }
                            alpha = ~(int)((Sqrt(distance2) - near) * 51.0f) & 0xFF;
                        } else {
                            if (pass == 1) {
                                shrub = Next(shrub);
                                continue;
                            }
                        }
                        Gum_LoadMatrix(shrub);
                        SetVec3(&size, scale, scale, scale);
                        Gum_Scale(&size);
                        if (!(material->flags & 8)) {
                            Extra *extras = shrub->extras;

                            func_0933D0((shrub->light & 0xFFFFFF) | (alpha << 24));
                            func_093610(&shrub->position, 1, shrub->extraCount, extras);
                        }
                        if (alpha != lastAlpha) {
                            lastAlpha = alpha;
                            func_0AC168(alpha);
                            func_0A8900(1, alpha >> 2, 5);
                        }
                        memset(&fade, 0, sizeof(fade));
                        fade.x = inverse;
                        fade.y = inverse;
                        fade.z = inverse;
                        fade.w = 1.0f;
                        List_AddConstants(lists->list, 0, &fade, 1);
                        Gum_UpdateMatrix();
                        List_AddRef(lists->list, geometry->packets, geometry->size >> 4);
                        if (casts) {
                            float gap = LengthSquared(shrub->position.x - sphere.center.x, shrub->position.y - sphere.center.y,
                                                      shrub->position.z - sphere.center.z);

                            if (alpha == 0xFF && gap <= radius2 && shadowed < 16) {
                                packets[shadowed] = geometry->packets;
                                sizes[shadowed] = geometry->size >> 4;
                                Gum_StoreMatrix(&matrices[shadowed]);
                                shadowed++;
                            }
                        }
                    }
                }
                shrub = Next(shrub);
            }
        }
    }
    func_0A7240(10);
    if (shadowed != 0) {
        Vec4 constant;
        Vec4 color;
        unsigned int k;

        func_0A8618(0x10);
        Clear(&color);
        color.x = 128.0f;
        color.y = 128.0f;
        color.z = 128.0f;
        color.w = D_0020B25C * 128.0f;
        constant = color;
        SendVector(lists->list, 0x6C01001B, &constant);
        for (k = 0; k < shadowed; k++) {
            Matrix texture;

            func_095630(&matrices[k]);
            List_SetBlend(lists->list, 0x44);
            EndBlock(lists->list);
            func_0A8900(1, 0, 5);
            func_0A8A20(1, 2);
            Gum_MatrixMode(3);
            Gum_StoreMatrix(&texture);
            EndBlock(lists->list);
            SendTextureMatrix(lists->list, &texture);
            EndBlock(lists->list);
            Gum_MatrixMode(2);
            Gum_LoadMatrix(&matrices[k]);
            Gum_UpdateMatrix();
            func_0A8540();
            List_AddRef(lists->list, packets[k], sizes[k]);
            EndBlock(lists->list);
        }
        Gum_MatrixMode(3);
        Gum_LoadIdentity();
    }
    List_SetClamp(lists->list, 0, 0);
    func_0A7240(10);
    func_0A7240(4);
    func_0A7220(9);
    func_0A7240(10);
    func_0A74C8(6);
    func_0A74D0(0);
    func_0AC168(0xFF);
    func_0A73A8(0, 0, 1, 0);
    Gum_MatrixMode(3);
    Gum_LoadIdentity();
    func_0A74C8(6);
    func_0A7240(3);
    func_0A7320(0xFF7F7F7F);
    func_0A8900(0, 0x40, 5);
    func_0A73B0(1.0f, 1.0f);
}
