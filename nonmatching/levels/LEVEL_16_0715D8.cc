/* RAC5 role
 * Symbol: func_0715D8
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
 * Evidence: func_06E5F0 is the sphere test of the renderer, func_076D40
 *   draws one detail level of a mesh of type 0x10000004 and func_079928
 *   draws a posed model. The table D_001F10E0 is filled the same way by the
 *   crate renderer. The camera position is read from the player returned by
 *   func_112CE8. The test against the point D_001A42F8 has no visible
 *   effect here, and the frame holds 128 unused bytes; the two matrices
 *   named there are a guess taken from another draw function.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0715D8; 5 USA placements
 */

/* USA LEVEL_16.REL:0x0715D8, 2120 bytes, 5 placements; measured 23 December 2026.
 * Profile prodg2953cxx, assembler r5900-loop6, options -fopt-stack -fbyte-bool
 * -fno-exceptions -g -mno-check-zero-division.
 * Compiled 2124 bytes; 75 differing words by position, 16 after alignment; first difference
 * +0x48. No matching credit.
 * Remaining difference: retail passes 1.0 to func_076D40 from the saved register $f21, this
 * source loads it again; about 15 instructions follow from it. The loop pass puts a
 * constant with one use back into that use, so the original has a second use of 1.0 in the
 * same block. LEVEL_01:0x07E550 has the same difference.
 * Reopen with a statement that uses the constant 1.0 a second time in that block.
 */
/* LEVEL_16:0x0715D8 -- draws a linked list of objects: works out the color and fade of each one, switches the blend and depth state when needed, then draws either its animated model or its fixed mesh, and records the fixed ones for a later pass. */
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
extern int D_0019AEA0;
extern Lighting *D_001B48A0;
extern struct {
    int value;
} D_001A4400;
extern struct {
    unsigned int value;
} D_001A4404;
extern unsigned int D_001A4198;
extern unsigned int D_001A41A0;
extern DrawEntry D_001F10E0[];

extern double sqrt(double x);
extern double func_196380(double a, double b);
extern double func_196960(int value);
extern float func_196AF0(double value);
extern double func_196DE0(float value);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern Player *func_112CE8(int index);
extern void func_08FD48(int a, int b);
extern void func_08FD50(int a, int b);
extern void func_08FD58(int a, int b);
extern void func_08FBC8(int a);
extern void func_08FE70(int a, int b, int c);
extern void func_08FE90(int a, int b, int c, int d, int e);
extern void func_08FE88(int a);
extern void func_08FD68(float a, float b);
extern void func_07DF10(unsigned int color);
extern void func_07E150(Vec4 *at, int count, int c, int d);
extern int func_07E0B0(Vec4 *at, int count, int c, int d);
extern void func_079928(Mesh *mesh, void *matrices, int detail, unsigned int skipped, int bind, int frame, float u, float v, float scale, int tinted, int lit);
extern void func_1044F0(Vec4 *out, Object *object, Vec3 *point);
extern int func_06E5F0(Vec4 *sphere);
extern void func_076D40(Object *object, Mesh *mesh, unsigned int detail, unsigned int layers, unsigned int color, unsigned int option,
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

static __inline__ float LengthSquared(const float *x, const float *y, const float *z)
{
    return *x * *x + *y * *y + *z * *z;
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
        return (D_001B48A0->ambient & 0xFFFFFF) | (shade & 0xFF000000);
    return D_001B48A0->ambient;
}

static __inline__ const float *Largest(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float Root(float x)
{
    return sqrtf(x);
}

static __inline__ float LargestOf(const Vec3 *v)
{
    return *Largest(Largest(&v->x, &v->y), &v->z);
}

static __inline__ float InnerSquare(const Object *object, float margin)
{
    return (object->range - margin) * (object->range - margin);
}

static __inline__ float DetailScale(const Object *object)
{
    float up = LengthSquared(&object->up.x, &object->up.y, &object->up.z);
    float forward = LengthSquared(&object->forward.x, &object->forward.y, &object->forward.z);
    float right = LengthSquared(&object->right.x, &object->right.y, &object->right.z);
    float size = Root(*Largest(Largest(&up, &forward), &right)) * object->type->shapes[object->shape].mesh->bounds->scale;

    return size;
}

static __inline__ void DrawFixed(Object *object, int mode, unsigned int shade, int visible, float factor)
{
    int lights;

    unsigned int ambient = shade;

    if (!(object->flags & 0xC0))
        ambient = AmbientColor(object, shade);
    func_07DF10(ambient);
    lights = func_07E0B0(&object->position, 2, 0, 0);
    func_076D40(object, object->type->shapes[object->shape].mesh, D_001A41A0, (unsigned short)~object->hidden, shade, 0, mode, 0, visible, object->u,
                object->v, object->tint, lights, object->lit, factor);
}

extern "C" void func_0715D8(Object *list, int mode)
{
    int tint;
    unsigned int color;
    Vec4 camera;
    int additive;
    int blended;
    Object *object;
    float directions[4][4]; /* unused; the retail frame reserves these 128 bytes with the next one */
    float colors[4][4];     /* unused */

    if (D_001B48A0 == 0)
        return;
    tint = D_001A4400.value;
    color = D_001A4404.value;
    additive = 0;
    blended = 0;
    Copy(&camera, &func_112CE8(D_0019AEA0)->position);
    func_08FD48(1, 1);
    func_08FD50(0, 1);
    func_08FD58(0, 0);
    func_08FBC8(9);
    func_08FBC8(4);
    func_08FBC8(0);
    func_08FE70(6, 0, 0xFF);
    func_08FE90(0, 2, 3, 0, 0);
    func_08FE88(0);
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
                float fade = func_196AF0(func_196380(func_196960(object->range), sqrt(func_196DE0(distance))));

                shade = (shade & 0xFFFFFF) | ((int)(alpha * fade) << 24);
                blend = 1;
            }
        }
        if (blend != blended) {
            blended = blend;
            func_08FE88(blended);
        }
        if (additive != ((object->flags & 0x80) != 0)) {
            additive ^= 1;
            func_08FD50(additive ? 4 : 0, 1);
        }
        if (object->animator) {
            Bounds *bounds;
            Vec3 scaling;
            Vec3 size;
            float scale;

            Gum_MatrixMode(2);
            Gum_LoadMatrix(object);
            func_07DF10(AmbientColor(object, shade));
            func_07E150(&object->position, object->flags & 0x400000 ? 3 : 2, 0, 0);
            bounds = object->type->shapes[object->shape].mesh->bounds;
            memset(&size, 0, sizeof(Vec3));
            size.x = bounds->scale;
            size.y = bounds->scale;
            size.z = bounds->scale;
            scaling = size;
            Gum_Scale(&scaling);
            func_08FD68(bounds->center, -bounds->height);
            D_001A4400.value = object->tint;
            D_001A4404.value = shade;
            scale = 0.125f;
            if (object->flags & 0x800000) {
                scale = 1.0f / DetailScale(object);
            }
            do {
                func_079928(object->type->shapes[object->shape].mesh, object->matrices, object->animator->detail, object->hidden, 1, object->lit,
                            object->u * 0.00390625f, object->v * 0.00390625f, scale, (object->flags & 0x10080000) != 0, (object->flags >> 26) & 1);
            } while (0);
        } else {
            Mesh *mesh = object->type->shapes[object->shape].mesh;
            Bounds *bounds;
            Vec4 sphere;
            Vec3 center;
            int visible;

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
            func_1044F0(&sphere, object, &center);
            visible = func_06E5F0(&sphere);
            if (visible == 0)
                continue;
            DrawFixed(object, mode, shade, visible, 1.0f);
            if (D_001A4198 != 16) {
                DrawEntry *entry = &D_001F10E0[D_001A4198];

                entry->object = object;
                entry->mesh = object->type->shapes[object->shape].mesh;
                entry->layers = ~object->hidden;
                D_001A4198++;
            }
        }
    }
    D_001A4400.value = tint;
    D_001A4404.value = color;
    if (blended)
        func_08FE88(0);
}
