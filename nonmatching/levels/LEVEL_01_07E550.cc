/* RAC5 role
 * Symbol: func_07E550
 * Name: DrawObjectList
 * Kind: descriptive
 * Subsystem: Rendering / Objects
 * Confidence: high
 * Behavior: Draws a linked list of objects. For each one it works out the
 *   color and the opacity, which falls off near the end of the draw range
 *   of the object, and switches the blend state when needed. An object with
 *   an animator is drawn with its posed model and its own scale; any other
 *   is drawn as a fixed mesh when its bounding sphere is in view, and up to
 *   16 of these are added to a table. The global tint and color are
 *   restored at the end. It returns nothing.
 * Evidence: func_07B460 is the sphere test of the renderer, func_0852C0
 *   draws one detail level of a mesh of type 0x10000004 and func_088350
 *   draws a posed model. The table D_0023AC58 is filled the same way by the
 *   crate renderer. The camera position comes from func_01A2A0. The test
 *   against the point D_001F62C8 has no visible effect here, and the frame
 *   holds 128 unused bytes; the two matrices named there are a guess taken
 *   from another draw function.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x07E550; 15 USA placements
 */

/* USA LEVEL_01.REL:0x07E550, 2072 bytes, 15 placements; measured 23 December 2026.
 * Profile prodg2953cxx, assembler r5900-loop6, options -fopt-stack -fbyte-bool
 * -fno-exceptions -g -mno-check-zero-division.
 * Compiled 2076 bytes; 75 differing words by position, 16 after alignment; first difference
 * +0x48. No matching credit.
 * Remaining difference: retail passes 1.0 to func_0852C0 from the saved register $f21, this
 * source loads it again; about 15 instructions follow from it. The loop pass puts a
 * constant with one use back into that use, so the original has a second use of 1.0 in the
 * same block. LEVEL_16:0x0715D8 has the same difference.
 * Reopen with a statement that uses the constant 1.0 a second time in that block.
 */
/* LEVEL_01:0x07E550 -- draws a linked list of objects: works out the color and fade of each one, switches the blend and depth state when needed, then draws either its animated model or its fixed mesh, and records the fixed ones for a later pass. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[8];
    float center;
    float height;
    float scale;
    char pad14[0xCC];
    Vec4 sphere;
} Bounds;

typedef struct {
    int pad00;
    int type;
    char pad08[0x14];
    Bounds *bounds;
} Mesh;

typedef struct {
    int pad00;
    Mesh *mesh;
    char pad08[0x2C];
} Shape;

typedef struct {
    int pad00;
    Shape *shapes;
} Class;

typedef struct {
    char pad00[0x0C];
    int detail;
} Animator;

typedef struct Object Object;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    unsigned char shape;
    char pad45[2];
    unsigned char lit;
    Animator *animator;
    Object *next;
    void *matrices;
    char pad54[0x10];
    int flags;
    unsigned int color;
    int tint;
    int pad70;
    unsigned short hidden;
    char pad76;
    unsigned char range;
    unsigned char u;
    unsigned char v;
};

typedef struct {
    unsigned int ambient;
} Lighting;

typedef struct {
    Object *object;
    Mesh *mesh;
    int layers;
} DrawEntry;

extern "C" void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern "C" void Gum_LoadMatrix(const Object *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern "C" void Gum_Scale(const Vec3 *scale) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");

extern "C" {
extern Lighting *D_00206D90;
extern struct {
    int value;
} D_001F63D0;
extern struct {
    unsigned int value;
} D_001F63D4;
extern unsigned int D_001F6168;
extern unsigned int D_001F6170;
extern DrawEntry D_0023AC58[];

extern double sqrt(double x);
extern double func_1EAEC0(int value);
extern double func_1EB340(float value);
extern double func_1EA8E0(double a, double b);
extern float func_1EB050(double value);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern void func_01A2A0(Vec4 *out);
extern void func_0A0A80(int a, int b);
extern void func_0A0A88(int a, int b);
extern void func_0A0A90(int a, int b);
extern void func_0A0908(int a);
extern void func_0A0BA8(int a, int b, int c);
extern void func_0A0BC8(int a, int b, int c, int d, int e);
extern void func_0A0BC0(int a);
extern void func_0A0AA0(float a, float b);
extern void func_08CD00(unsigned int color);
extern void func_08CF40(Vec4 *at, int count, int c, int d);
extern int func_08CEA0(Vec4 *at, int count, int c, int d);
extern void func_088350(Mesh *mesh, void *matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_125E78(Vec4 *out, Object *object, Vec3 *point);
extern int func_07B460(Vec4 *sphere);
extern void func_0852C0(Object *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color, unsigned int option,
                        unsigned int mode, unsigned int flags, unsigned int buffer, unsigned char alpha, unsigned char pass,
                        unsigned int tint, unsigned int context, unsigned short group, float factor);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

}

static __inline__ float LengthSquared(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ int KeepsAlpha(const Object *object)
{
    return object->flags & 0x8000000;
}

static __inline__ unsigned int AmbientColor(const Object *object, unsigned int shade)
{
    if (KeepsAlpha(object))
        return (D_00206D90->ambient & 0xFFFFFF) | (shade & 0xFF000000);
    return D_00206D90->ambient;
}

static __inline__ void SquareLength(float *out, float x, float y, float z)
{
    *out = x * x + y * y + z * z;
}

static __inline__ const float *Largest(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float Root(float x)
{
    return sqrtf(x);
}

static __inline__ float InnerSquare(const Object *object, float margin)
{
    return (object->range - margin) * (object->range - margin);
}

static __inline__ void Uniform(Vec3 *out, const Bounds *bounds)
{
    Vec3 v;

    memset(&v, 0, sizeof(v));
    v.x = bounds->scale;
    v.y = bounds->scale;
    v.z = bounds->scale;
    *out = v;
}

extern "C" void func_07E550(Object *list, int mode)
{
    int tint;
    unsigned int color;
    Vec4 camera;
    float directions[4][4]; /* unused, as is the next matrix; the retail frame reserves these 128 bytes */
    float colors[4][4];
    int additive;
    int blended;
    Object *object;

    if (D_00206D90 == 0)
        return;
    tint = D_001F63D0.value;
    color = D_001F63D4.value;
    additive = 0;
    blended = 0;
    func_01A2A0(&camera);
    func_0A0A80(1, 1);
    func_0A0A88(0, 1);
    func_0A0A90(0, 0);
    func_0A0908(9);
    func_0A0908(4);
    func_0A0908(0);
    func_0A0BA8(6, 0, 0xFF);
    func_0A0BC8(0, 2, 3, 0, 0);
    func_0A0BC0(0);
    for (object = list; object; object = object->next) {
        unsigned int shade;
        int alpha;
        int blend = 0;

        if (object->flags & 0xC0) {
            shade = object->color;
            alpha = shade >> 24;
            blend = alpha != 0xFF;
        } else if (KeepsAlpha(object)) {
            shade = (object->color & 0xFF000000) | 0xFFFFFF;
            alpha = shade >> 24;
        } else {
            alpha = 0xFF;
            shade = 0xFFFFFFFF;
        }
        if (alpha == 0)
            continue;
        if (object->range) {
            float distance = DistanceSquared(&object->position, &camera);

            if (distance > object->range * object->range)
                continue;
            if (distance > InnerSquare(object, 1.0f)) {
                float fade = func_1EB050(func_1EA8E0(func_1EAEC0(object->range), sqrt(func_1EB340(distance))));

                shade = (shade & 0xFFFFFF) | ((int)(alpha * fade) << 24);
                blend = 1;
            }
        }
        if (blend != blended) {
            blended = blend;
            func_0A0BC0(blended);
        }
        if (additive != ((object->flags & 0x80) != 0)) {
            additive ^= 1;
            func_0A0A88(additive ? 4 : 0, 1);
        }
        if (object->animator) {
            Bounds *bounds;
            Vec3 scaling;
            float scale;

            Gum_MatrixMode(2);
            Gum_LoadMatrix(object);
            func_08CD00(AmbientColor(object, shade));
            func_08CF40(&object->position, object->flags & 0x400000 ? 3 : 2, 0, 0);
            bounds = object->type->shapes[object->shape].mesh->bounds;
            Uniform(&scaling, bounds);
            Gum_Scale(&scaling);
            func_0A0AA0(bounds->center, -bounds->height);
            D_001F63D0.value = object->tint;
            D_001F63D4.value = shade;
            scale = 0.125f;
            if (object->flags & 0x800000) {
                float up, forward, right;
                float size;

                SquareLength(&up, object->up.x, object->up.y, object->up.z);
                SquareLength(&forward, object->forward.x, object->forward.y, object->forward.z);
                right = LengthSquared(object->right.x, object->right.y, object->right.z);
                size = Root(*Largest(Largest(&up, &forward), &right)) * object->type->shapes[object->shape].mesh->bounds->scale;

                scale = 1.0f / size;
            }
            {
                int lit = (object->flags >> 26) & 1;

                func_088350(object->type->shapes[object->shape].mesh, object->matrices, object->animator->detail, object->hidden, 1, object->lit, object->u * 0.00390625f, object->v * 0.00390625f, scale, (object->flags & 0x10080000) != 0, lit);
            }
        } else {
            Mesh *mesh = object->type->shapes[object->shape].mesh;
            Bounds *bounds;
            Vec4 sphere;
            Vec3 center;
            int visible;
            int lights;
            unsigned int ambient;
            float factor = 1.0f;

            if (mesh->type != 0x10000004)
                continue;
            bounds = mesh->bounds;
            center.x = bounds->sphere.x * 0.01f;
            center.y = bounds->sphere.y * 0.01f;
            center.z = bounds->sphere.z * 0.01f;
            sphere.w = bounds->sphere.w * 0.01f;
            if (object->flags & 0x800000) {
                float up = LengthSquared(object->up.x, object->up.y, object->up.z);
                float forward = LengthSquared(object->forward.x, object->forward.y, object->forward.z);
                float right = LengthSquared(object->right.x, object->right.y, object->right.z);

                sphere.w *= sqrtf(MAX(MAX(up, forward), right));
            }
            func_125E78(&sphere, object, &center);
            visible = func_07B460(&sphere);
            if (visible == 0)
                continue;
            ambient = shade;
            if (!(object->flags & 0xC0))
                ambient = AmbientColor(object, shade);
            func_08CD00(ambient);
            lights = func_08CEA0(&object->position, 2, 0, 0);
            func_0852C0(object, object->type->shapes[object->shape].mesh, D_001F6170, (unsigned short)~object->hidden, shade, 0, mode, 0, visible, object->u,
                        object->v, object->tint, lights, object->lit, factor);
            if (D_001F6168 != 16) {
                DrawEntry *entry = &D_0023AC58[D_001F6168];

                entry->object = object;
                entry->mesh = object->type->shapes[object->shape].mesh;
                entry->layers = ~object->hidden;
                D_001F6168++;
            }
        }
    }
    D_001F63D0.value = tint;
    D_001F63D4.value = color;
    if (blended)
        func_0A0BC0(0);
}
