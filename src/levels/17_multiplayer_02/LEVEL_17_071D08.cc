/* RAC5 role
 * Symbol: func_071D08
 * Name: DrawObjectList
 * Kind: descriptive
 * Subsystem: Rendering / Objects
 * Confidence: high
 * Behavior: Draws a linked list of objects. For each one it works out the
 *   color and the opacity, which falls off near the end of the draw range of
 *   the object, and switches the blend state when needed. An object with an
 *   animator is drawn with its posed model and its own scale; any other is
 *   drawn as a fixed mesh when its bounding sphere is in view, and up to 16 of
 *   these are added to a table. The global tint and color are restored at the
 *   end. It returns nothing.
 * Evidence: func_06EC28 is the sphere test of the renderer, func_0777B8
 *   draws one detail level of a mesh of type 0x10000004 and func_07A3A0 draws
 *   a posed model. The table D_001E23E0 is filled the same way by the crate
 *   renderer. The camera position is read from the player returned by
 *   func_112478. The test against the point D_001978F8 has no visible effect
 *   here, and the frame holds 128 unused bytes; the two matrices named there
 *   are a guess taken from another draw function.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x071D08; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x071D08 */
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

typedef struct {
    char pad00[0x30];
    Vec4 position;
} Player;

extern "C" void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern "C" void Gum_LoadMatrix(const Object *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern "C" void Gum_Scale(const Vec3 *scale) __asm__("Scale__Q34scee3Psp3GumPC14ScePspFVector3");

extern "C" {
extern int D_0018E4A0;
extern Lighting *D_001A7EA0;
extern struct {
    int value;
} D_00197A00;
extern struct {
    unsigned int value;
} D_00197A04;
extern unsigned int D_00197798;
extern unsigned int D_001977A0;
extern DrawEntry D_001E23E0[];
extern Vec3 D_001978F8;

extern double sqrt(double x);
extern double func_189FA8(int value);
extern double func_18A428(float value);
extern double func_1899C8(double a, double b);
extern float func_18A138(double value);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern Player *func_112478(int index);
extern void func_08F240(int a, int b);
extern void func_08F248(int a, int b);
extern void func_08F250(int a, int b);
extern void func_08F0C0(int a);
extern void func_08F368(int a, int b, int c);
extern void func_08F388(int a, int b, int c, int d, int e);
extern void func_08F380(int a);
extern void func_08F260(float a, float b);
extern void func_07E950(unsigned int color);
extern void func_07EB90(Vec4 *at, int count, int c, int d);
extern int func_07EAF0(Vec4 *at, int count, int c, int d);
extern void func_07A3A0(Mesh *mesh, void *matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_103B00(Vec4 *out, Object *object, Vec3 *point);
extern int func_06EC28(Vec4 *sphere);
extern void func_0777B8(Object *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color, unsigned int option,
                        unsigned int mode, unsigned int flags, unsigned int buffer, unsigned char alpha, unsigned char pass,
                        unsigned int tint, unsigned int context, unsigned short group, float factor);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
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

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ bool IsNear(const Vec4 &sphere, const Vec3 &point, float margin)
{
    return LengthSquared(sphere.x - point.x, sphere.y - point.y, sphere.z - point.z) < Square(sphere.w + margin);
}

static __inline__ int KeepsAlpha(const Object *object)
{
    return object->flags & 0x8000000;
}

static __inline__ unsigned int AmbientColor(const Object *object, unsigned int shade)
{
    if (KeepsAlpha(object))
        return (D_001A7EA0->ambient & 0xFFFFFF) | (shade & 0xFF000000);
    return D_001A7EA0->ambient;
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

extern "C" void func_071D08(Object *list, int mode)
{
    int tint;
    unsigned int color;
    Vec4 camera;
    float directions[4][4]; /* unused, as is the next matrix; the retail frame reserves these 128 bytes */
    float colors[4][4];
    int additive;
    int blended;
    Object *object;

    if (D_001A7EA0 == 0)
        return;
    tint = D_00197A00.value;
    color = D_00197A04.value;
    additive = 0;
    blended = 0;
    Copy(&camera, &func_112478(D_0018E4A0)->position);
    func_08F240(1, 1);
    func_08F248(0, 1);
    func_08F250(0, 0);
    func_08F0C0(9);
    func_08F0C0(4);
    func_08F0C0(0);
    func_08F368(6, 0, 0xFF);
    func_08F388(0, 2, 3, 0, 0);
    func_08F380(0);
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
                float fade = func_18A138(func_1899C8(func_189FA8(object->range), sqrt(func_18A428(distance))));

                shade = (shade & 0xFFFFFF) | ((int)(alpha * fade) << 24);
                blend = 1;
            }
        }
        if (blend != blended) {
            blended = blend;
            func_08F380(blended);
        }
        if (additive != ((object->flags & 0x80) != 0)) {
            additive ^= 1;
            func_08F248(additive ? 4 : 0, 1);
        }
        if (object->animator) {
            Bounds *bounds;
            Vec3 scaling;
            float scale;

            Gum_MatrixMode(2);
            Gum_LoadMatrix(object);
            func_07E950(AmbientColor(object, shade));
            func_07EB90(&object->position, object->flags & 0x400000 ? 3 : 2, 0, 0);
            bounds = object->type->shapes[object->shape].mesh->bounds;
            Uniform(&scaling, bounds);
            Gum_Scale(&scaling);
            func_08F260(bounds->center, -bounds->height);
            D_00197A00.value = object->tint;
            D_00197A04.value = shade;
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

                func_07A3A0(object->type->shapes[object->shape].mesh, object->matrices, object->animator->detail, object->hidden, 1, object->lit, object->u * 0.00390625f, object->v * 0.00390625f, scale, (object->flags & 0x10080000) != 0, lit);
            }
        } else {
            Mesh *mesh = object->type->shapes[object->shape].mesh;
            Bounds *bounds;
            Vec4 sphere;
            Vec3 center;
            int visible;
            int lights;
            unsigned int ambient;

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
            func_103B00(&sphere, object, &center);
            visible = func_06EC28(&sphere);
            if (visible == 0)
                continue;
            if (object->flags & 0xC0)
                ambient = shade;
            else
                ambient = AmbientColor(object, shade);
            func_07E950(ambient);
            lights = func_07EAF0(&object->position, 2, 0, 0);
            func_0777B8(object, object->type->shapes[object->shape].mesh, D_001977A0, (unsigned short)~object->hidden, shade, 0, mode, 0, visible, object->u,
                        object->v, object->tint, lights, object->lit, 1.0f);
            /* The result is not read here; the two sibling draw loops use the same test at this place. The game still takes
             * the 1.0 of the call above from the saved register that a second use of the constant keeps alive. */
            if (IsNear(sphere, D_001978F8, 1.0f))
                visible = 3; /* FAKEMATCH: nobody reads the result of this test; it only accounts for the saved register that holds the 1.0 of the call above; without it the code is 4 bytes longer */
            if (D_00197798 != 16) {
                DrawEntry *entry = &D_001E23E0[D_00197798];

                entry->object = object;
                entry->mesh = object->type->shapes[object->shape].mesh;
                entry->layers = ~object->hidden;
                D_00197798++;
            }
        }
    }
    D_00197A00.value = tint;
    D_00197A04.value = color;
    if (blended)
        func_08F380(0);
}
