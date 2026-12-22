/* RAC5 role
 * Symbol: func_07A7B8
 * Name: PrepareVisibleObjects
 * Kind: descriptive
 * Subsystem: Renderer / Object
 * Confidence: high
 * Behavior: Goes through all object pools once per frame before drawing. It
 *   skips hidden objects and objects outside their own draw range, builds a
 *   bounding sphere from the running animation, the mesh or a default of 0.5,
 *   scales it, and tests it against the view with func_077EF8. Objects that
 *   stay visible are linked into the transparent list D_001DFF64 when their
 *   color, flags or a mesh material ask for it, otherwise into the opaque list
 *   D_001DFF60. Objects with an animator that were not updated yet get their
 *   pose updated. Registered callbacks run before the walk, or after it when
 *   they are marked late.
 * Evidence: The walk over the pools of D_001F0890 matches LEVEL_01:0x07D9E8;
 *   the function at 0x08BC10 is ANIM_Begin and the one at 0x08BC60 is
 *   ANIM_End. The parameter turns the callbacks on; when it is 0 only the
 *   lists and poses are made.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x07A7B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x07A7B8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Sphere {
    Vec3 center;
    float radius;
} Sphere;

typedef struct Matrix {
    Vec4 row[4];
} Matrix;

typedef struct Material {
    char pad00[0x68];
    unsigned int flags;
    char pad6C[0x8C];
} Material;

typedef struct MeshInfo {
    char pad00[0x10];
    float scale;
    char pad14[0xCC];
    Sphere bounds;
} MeshInfo;

typedef struct Mesh {
    int pad00;
    unsigned int kind;
    unsigned int material_count;
    Material *materials;
    char pad10[0xC];
    MeshInfo *info;
} Mesh;

typedef struct Variant {
    int pad00;
    Mesh *mesh;
    char pad08[0x2C];
} Variant;

typedef struct Object Object;

typedef struct Clip {
    char pad00[0x24];
    float radius;
} Clip;

typedef struct Track {
    int pad00;
    Clip *clip;
} Track;

typedef struct Animator {
    int pad00;
    unsigned int flags;
    char pad08[0xC];
    Track *track;
    Track *blend;
    char pad1C[0xB8];
    void (*custom)(Object *object, void *argument);
    void *argument;
    void (*updated)(Object *object);
    void (*prepare)(Object *object);
} Animator;

typedef union ObjectFlags {
    int all;
    struct {
        unsigned int low : 25;
        unsigned int animated : 1;
        unsigned int high : 6;
    } bits;
} ObjectFlags;

struct Object {
    Matrix matrix;
    void *cls;
    unsigned char variant;
    char pad45[3];
    Animator *animator;
    Object *next;
    int frame;
    char pad54[0x10];
    ObjectFlags flags;
    unsigned int color;
    char pad6C[0xB];
    unsigned char range;
    char pad78[8];
};

typedef struct Pool Pool;

typedef struct Class {
    char pad00[0x3C];
    unsigned int flags;
    char pad40[0x10];
    void (*prepare)(Pool *pool);
} Class;

struct Pool {
    int pad00;
    Variant *variants;
    int pad08;
    Object *objects;
    Class *cls;
    char pad14[0x1C];
    int capacity;
    char pad34[8];
    unsigned char loaded;
    char pad3D[3];
    unsigned short count;
    unsigned short waiting;
};

typedef struct PoolTable {
    char pad00[0x34];
    Pool *pools;
    int count;
} PoolTable;

typedef struct Callback {
    int argument;
    void (*run)(int argument);
    int late;
} Callback;

extern PoolTable *D_001F0890;
extern int D_0022200C;
extern Callback D_00222010[];
extern Object *D_001DFF60;
extern Object *D_001DFF64;
extern int D_00222F60;

extern float sqrtf(float x);
extern void func_019710(Vec4 *out);
extern void func_11EF40(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern int func_077EF8(Sphere *sphere);
extern void func_085D70(Animator *animator);
extern void func_088590(void);
extern void func_085B58(Animator *animator);
extern void func_085CD0(Animator *animator, int value);
extern void func_07F340(Object *object);
extern void func_0885E0(void);

static inline float DistanceSq(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline void LengthSq(float *out, float x, float y, float z)
{
    *out = x * x + y * y + z * z;
}

static inline const float *MaxRef(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline Mesh *GetMesh(Pool *pool, Object *object)
{
    return pool->variants[object->variant].mesh;
}

static inline unsigned char HasTransparentMaterial(Mesh *mesh)
{
    unsigned int i;

    for (i = 0; i < mesh->material_count; i++) {
        if (mesh->materials[i].flags & 1)
            return 1;
    }
    return 0;
}

static inline int IsTransparent(Object *object, Pool *pool, int flags)
{
    int mixed = (flags & 0x80) | ((object->color & 0xFF000000) != 0xFF000000 && (flags & 0x40)) | (flags & 0x8000000);

    mixed |= HasTransparentMaterial(GetMesh(pool, object));
    return mixed;
}

void func_07A7B8(int run)
{
    Vec4 eye;
    Object **opaque;
    Object **transparent;
    Pool *pool;
    Pool *end;
    Callback *callback;
    Callback *last_callback;

    if (D_001F0890 == 0)
        return;
    callback = D_00222010;
    last_callback = callback + D_0022200C;
    if (run) {
        for (; callback < last_callback; callback++) {
            if (callback->late == 0)
                callback->run(callback->argument);
        }
    }
    D_001DFF60 = 0;
    D_001DFF64 = 0;
    opaque = &D_001DFF60;
    transparent = &D_001DFF64;
    func_019710(&eye);
    pool = D_001F0890->pools;
    end = pool + D_001F0890->count;
    for (; pool != end; pool++) {
        Object *object;
        Object *last;
        int left;
        Class *cls;

        cls = pool->cls;
        if (run && cls->prepare != 0)
            cls->prepare(pool);
        if (pool->cls->flags & 0x200)
            continue;
        if (pool->loaded == 0)
            continue;
        object = pool->objects;
        last = object + pool->capacity;
        left = pool->count;
        for (; object != last && left != 0; object++) {
            int flags = object->flags.all;
            int visible;
            int always;
            int inside;
            int hidden;
            Variant *variant;
            Sphere sphere;

            if ((flags ^ 1) & 1)
                continue;
            left--;
            object->next = 0;
            if ((flags & 0x40020) == 0x20)
                continue;
            hidden = flags & 0x20;
            visible = hidden <= 0;
            always = flags & 0x40000;
            if (object->range != 0 && visible) {
                if (DistanceSq((Vec3 *)&object->matrix.row[3], (Vec3 *)&eye) > (float)(object->range * object->range)) {
                    if (!always)
                        continue;
                    visible = 0;
                }
            }
            variant = &pool->variants[object->variant];
            sphere.center.x = object->matrix.row[3].x;
            sphere.center.y = object->matrix.row[3].y;
            sphere.center.z = object->matrix.row[3].z;
            if (object->animator != 0 && (object->animator->track != 0 || object->animator->blend != 0)) {
                sphere.radius = 0.0f;
                if (object->animator->track != 0)
                    sphere.radius = object->animator->track->clip->radius;
                if (object->animator->blend != 0) {
                    if (object->animator->blend->clip->radius > sphere.radius)
                        sphere.radius = object->animator->blend->clip->radius;
                }
            } else if (variant->mesh != 0) {
                MeshInfo *info = variant->mesh->info;
                Vec3 center;

                center.x = info->bounds.center.x * 0.01f;
                center.y = info->bounds.center.y * 0.01f;
                center.z = info->bounds.center.z * 0.01f;
                sphere.radius = info->bounds.radius * 0.01f;
                func_11EF40(&sphere.center, &object->matrix, &center);
            } else {
                sphere.radius = 0.5f;
            }
            if (flags & 0x800000) {
                float up;
                float front;
                float right;

                LengthSq(&up, object->matrix.row[1].x, object->matrix.row[1].y, object->matrix.row[1].z);
                LengthSq(&front, object->matrix.row[2].x, object->matrix.row[2].y, object->matrix.row[2].z);
                right = object->matrix.row[0].x * object->matrix.row[0].x + object->matrix.row[0].y * object->matrix.row[0].y + object->matrix.row[0].z * object->matrix.row[0].z;
                sphere.radius *= Sqrt(*MaxRef(MaxRef(&up, &front), &right));
            }
            if (GetMesh(pool, object)->kind == 0x10000001)
                sphere.radius *= GetMesh(pool, object)->info->scale;
            inside = func_077EF8(&sphere);
            if (inside == 0) {
                if (object->animator != 0 && !(object->animator->flags & 0x200))
                    object->animator->flags |= 0x80;
                if (!always)
                    continue;
                visible = 0;
            }
            if (inside == 3)
                object->flags.all |= 0x80000;
            else
                object->flags.all &= ~0x80000;
            object->flags.bits.animated = object->animator != 0;
            if (visible) {
                if (IsTransparent(object, pool, flags)) {
                    *transparent = object;
                    transparent = &object->next;
                } else {
                    *opaque = object;
                    opaque = &object->next;
                }
                object->flags.all |= 0x200;
            }
            if (object->animator != 0 && object->frame == 0) {
                object->animator->flags &= ~0x80;
                func_085D70(object->animator);
                if (object->animator->custom != 0) {
                    object->animator->custom(object, object->animator->argument);
                } else {
                    func_088590();
                    func_085B58(object->animator);
                    if (object->animator->prepare != 0)
                        object->animator->prepare(object);
                    func_085CD0(object->animator, 1);
                    func_07F340(object);
                    func_0885E0();
                }
                if (run && object->animator->updated != 0)
                    object->animator->updated(object);
                object->frame = D_00222F60;
            }
        }
    }
    *opaque = 0;
    *transparent = 0;
    if (run) {
        callback = D_00222010;
        last_callback = callback + D_0022200C;
        for (; callback < last_callback; callback++) {
            if (callback->late != 0)
                callback->run(callback->argument);
        }
    }
}
