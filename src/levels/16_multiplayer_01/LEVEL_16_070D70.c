/* RAC5 role
 * Symbol: func_070D70
 * Name: CollectVisibleObjects
 * Kind: descriptive
 * Subsystem: Moby processing / Visibility
 * Confidence: high
 * Behavior: Builds the two draw lists of the frame from the objects of all
 *   groups. With the argument set it first runs the early callbacks, the
 *   update of each group class and, at the end, the late callbacks. An active
 *   object is skipped when it is hidden or too far from the player, unless a
 *   flag keeps it alive. Its bounding sphere comes from its animation banks or
 *   its model, scaled by its matrix, and is tested against the view. Visible
 *   objects are linked into the opaque or the translucent list. Then the
 *   animation of each kept object is advanced once per frame. Returns nothing.
 * Evidence: func_06E5F0 is the sphere test, whose results 0 and 3 set the
 *   culled and clipped flags. ANIM_Begin and ANIM_End are the names of
 *   func_07D1B8 and func_07D208. D_001F0F58 is the callback table filled by
 *   LEVEL_16:0x073740. D_001F1C60 is stored per object and works as a frame
 *   stamp, which is inferred. The list heads D_001A4190 and D_001A4194 are
 *   read by the draw routines.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x070D70; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x070D70 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 pos;
    float radius;
} Sphere;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix4;

typedef struct {
    unsigned int flags;
    char pad04[0xF4];
} Mesh;

typedef struct {
    char pad00[0x10];
    float size;
    char pad14[0xCC];
    Sphere bound;
} ModelScale;

typedef struct {
    char pad00[4];
    unsigned int kind;
    unsigned int meshCount;
    char *meshes;
    char pad10[0xC];
    ModelScale *scale;
} Model;

typedef struct {
    char pad00[4];
    Model *model;
    char pad08[0x2C];
} Part;

typedef struct {
    char pad00[0x24];
    float radius;
} AnimInfo;

typedef struct {
    char pad00[4];
    AnimInfo *info;
} AnimBank;

typedef struct Object Object;

typedef struct {
    char pad00[4];
    unsigned int flags;
    char pad08[0xC];
    AnimBank *first;
    AnimBank *second;
    char pad1C[0xB8];
    void (*pose)(Object *o, int argument);
    int poseArgument;
    void (*after)(Object *o);
    void (*blend)(Object *o);
} Animator;

struct Object {
    Matrix4 matrix;
    char pad40[4];
    unsigned char part;
    char pad45[3];
    Animator *animator;
    Object *next;
    unsigned int frame;
    char pad54[0x10];
    unsigned int flags;
    unsigned int color;
    char pad6C[0xB];
    unsigned char range;
    char pad78[8];
};

typedef struct Group Group;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
    char pad40[0x10];
    void (*update)(Group *group);
} GroupClass;

struct Group {
    char pad00[4];
    Part *parts;
    char pad08[4];
    Object *objects;
    GroupClass *cls;
    char pad14[0x1C];
    unsigned int count;
    char pad34[8];
    unsigned char active;
    char pad3D[3];
    unsigned short used;
    char pad42[2];
};

typedef struct {
    char pad00[0x34];
    Group *groups;
    unsigned int groupCount;
} World;

typedef struct {
    void *argument;
    void (*function)(void *argument);
    int late;
} Callback;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
} Player;

extern World *D_001B48A0;
extern unsigned int D_001F0F54;
extern Callback D_001F0F58[];
extern int D_0019AEA0;
extern Object *D_001A4190;
extern Object *D_001A4194;
extern unsigned int D_001F1C60;

extern void *func_112CE8(int index);
extern int func_06E5F0(Sphere *sphere);
extern void func_075310(Object *o);
extern void func_07A778(Animator *animator);
extern void func_07A8F0(Animator *animator, int value);
extern void func_07A990(Animator *animator);
extern void func_07D1B8(void);
extern void func_07D208(void);
extern void func_1044F0(Vec3 *out, Matrix4 *m, Vec3 *in);

static __inline__ void Copy4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float *Max(float *a, float *b)
{
    return (*b < *a) ? a : b;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float *Element(Matrix4 *m, unsigned int row, unsigned int column)
{
    return (float *)m + column + row * 4;
}

static __inline__ float RowLengthSquared(Matrix4 *m, unsigned int row)
{
    return *Element(m, row, 0) * *Element(m, row, 0) + *Element(m, row, 1) * *Element(m, row, 1) + *Element(m, row, 2) * *Element(m, row, 2);
}

static __inline__ float MatrixScale(Matrix4 *m)
{
    float up = RowLengthSquared(m, 1);
    float forward = RowLengthSquared(m, 2);
    float right = RowLengthSquared(m, 0);

    return Sqrt(*Max(Max(&up, &forward), &right));
}

static __inline__ float DistanceSquared(Vec4 *a, Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ int HasTranslucentMesh(Model *model)
{
    unsigned int i;

    for (i = 0; i < model->meshCount; i++) {
        if (((Mesh *)(model->meshes + 0x68 + i * 0xF8))->flags & 1) {
            return 1;
        }
    }
    return 0;
}

static __inline__ int Square(int value)
{
    return value * value;
}

static __inline__ int IsBlended(int blended, Model *model)
{
    return HasTranslucentMesh(model) | blended;
}

static __inline__ int IsInactive(unsigned int flags)
{
    return (flags & 1) == 0;
}

void func_070D70(int run)
{
    Vec4 camera;
    int index;
    Object **opaque;
    Object **translucent;
    Group *group;
    Group *lastGroup;
    GroupClass *cls;
    Object *o;
    Object *last;
    unsigned int left;
    unsigned int flags;
    Callback *callback;
    Callback *lastCallback;

    if (D_001B48A0 == 0) {
        return;
    }
    callback = D_001F0F58;
    lastCallback = callback + D_001F0F54;
    if (run) {
        for (; callback < lastCallback; callback++) {
            if (callback->late == 0) {
                callback->function(callback->argument);
            }
        }
    }
    index = D_0019AEA0;
    opaque = &D_001A4190;
    translucent = &D_001A4194;
    *opaque = 0;
    *translucent = 0;
    Copy4(&camera, &((Player *)func_112CE8(index))->pos);
    group = D_001B48A0->groups;
    lastGroup = group + D_001B48A0->groupCount;
    for (; group != lastGroup; group++) {
        cls = group->cls;
        if (run && cls->update != 0) {
            cls->update(group);
        }
        if (group->cls->flags & 0x200) {
            continue;
        }
        if (group->active == 0) {
            continue;
        }
        o = group->objects;
        last = o + group->count;
        left = group->used;
        for (; o != last && left != 0; o++) {
            int visible;
            int hidden;
            unsigned int keep;
            int side;
            int animated;
            Part *part;
            Sphere sphere;

            flags = o->flags;
            if (IsInactive(flags)) {
                continue;
            }
            left--;
            o->next = 0;
            if ((flags & 0x40020) == 0x20) {
                continue;
            }
            hidden = flags & 0x20;
            visible = hidden <= 0;
            keep = flags & 0x40000;
            if (o->range != 0 && visible) {
                if (DistanceSquared(&o->matrix.pos, &camera) > (float)Square(o->range)) {
                    if (keep == 0) {
                        continue;
                    }
                    visible = 0;
                }
            }
            part = &group->parts[o->part];
            sphere.pos.x = o->matrix.pos.x;
            sphere.pos.y = o->matrix.pos.y;
            sphere.pos.z = o->matrix.pos.z;
            if (o->animator != 0 && (o->animator->first != 0 || o->animator->second != 0)) {
                sphere.radius = 0.0f;
                if (o->animator->first != 0) {
                    sphere.radius = o->animator->first->info->radius;
                }
                if (o->animator->second != 0) {
                    if (o->animator->second->info->radius > sphere.radius) {
                        sphere.radius = o->animator->second->info->radius;
                    }
                }
            } else if (part->model != 0) {
                ModelScale *scale = part->model->scale;
                Vec3 center;

                center.x = scale->bound.pos.x * 0.01f;
                center.y = scale->bound.pos.y * 0.01f;
                center.z = scale->bound.pos.z * 0.01f;
                sphere.radius = scale->bound.radius * 0.01f;
                func_1044F0(&sphere.pos, &o->matrix, &center);
            } else {
                sphere.radius = 0.5f;
            }
            if (flags & 0x800000) {
                sphere.radius *= MatrixScale(&o->matrix);
            }
            if (group->parts[o->part].model->kind == 0x10000001) {
                sphere.radius *= group->parts[o->part].model->scale->size;
            }
            side = func_06E5F0(&sphere);
            if (side == 0) {
                if (o->animator != 0 && (o->animator->flags & 0x200) == 0) {
                    o->animator->flags |= 0x80;
                }
                if (keep == 0) {
                    continue;
                }
                visible = 0;
            } else if (o->animator != 0) {
                o->animator->flags |= 0x200;
                o->animator->flags &= ~0x80;
            }
            if (side == 3) {
                o->flags |= 0x80000;
            } else {
                o->flags &= ~0x80000;
            }
            animated = o->animator != 0;
            o->flags = (o->flags & ~0x2000000) | (animated << 25);
            if (visible) {
                int blended = (flags & 0x80) | ((o->color & 0xFF000000) != 0xFF000000 && (flags & 0x40) != 0) | (flags & 0x8000000);

                blended = IsBlended(blended, group->parts[o->part].model);
                if (blended) {
                    *translucent = o;
                    translucent = &o->next;
                } else {
                    *opaque = o;
                    opaque = &o->next;
                }
                o->flags |= 0x200;
            }
            if (o->animator != 0 && o->frame == 0) {
                o->animator->flags &= ~0x80;
                func_07A990(o->animator);
                if (o->animator->pose != 0) {
                    o->animator->pose(o, o->animator->poseArgument);
                } else {
                    func_07D1B8();
                    func_07A778(o->animator);
                    if (o->animator->blend != 0) {
                        o->animator->blend(o);
                    }
                    func_07A8F0(o->animator, 1);
                    func_075310(o);
                    func_07D208();
                }
                if (run && o->animator->after != 0) {
                    o->animator->after(o);
                }
                o->frame = D_001F1C60;
            }
        }
    }
    *opaque = 0;
    *translucent = 0;
    if (run) {
        callback = D_001F0F58;
        lastCallback = callback + D_001F0F54;
        for (; callback < lastCallback; callback++) {
            if (callback->late != 0) {
                callback->function(callback->argument);
            }
        }
    }
}
