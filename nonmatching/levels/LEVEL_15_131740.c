/* USA LEVEL_15.REL and LEVEL_21.REL at 0x131740.
 * Linked with pinned, 1200 of 1280 bytes.
 * 300 differing words by offset, first difference at +0x0.
 * Recover the stack aggregate fields and their lifetimes across the four
 * sqrtf sites, then reconcile the comparator signature before qualification.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    int id;
    char pad04[0x30];
    Vec3 minimum;
    Vec3 maximum;
} CollisionBounds;

typedef struct {
    char pad00[8];
    CollisionBounds *bounds;
} InstanceClass;

typedef struct {
    char pad00[0x40];
    InstanceClass *definition;
    char pad44[0x18];
    unsigned int color;
    unsigned char pad60;
    unsigned char flags;
    unsigned char extra_count;
    unsigned char pad63;
} SourceInstance;

typedef struct {
    char pad00[4];
    int object_id;
    char pad08[8];
    SourceInstance *instances;
    int count;
} SourceGroup;

typedef struct {
    char pad00[0x24];
    SourceGroup *groups;
    int group_count;
    char pad2C[4];
    int instance_count;
} LevelData;

typedef struct {
    char pad00[0xE0];
    Vec3 center;
    float radius;
} Model;

typedef struct {
    char pad00[0x1C];
    Model *model;
} Asset;

typedef struct {
    Transform transform;
    unsigned short flags;
    unsigned short key;
    Vec3 center;
    float radius;
    unsigned int color;
    char pad48[0x10];
    CollisionBounds *bounds;
    void *effect;
    Vec3 original_position;
    SourceInstance *source;
} Instance;

typedef struct {
    SourceGroup *source;
    Instance *first;
    int count;
    char model[0xB0];
} Group;

typedef struct {
    char pad00[0xE4];
    Instance *instances;
    int instance_count;
    Group *groups;
    int group_count;
    char padF4[4];
    int max_bounds_id;
    char padFC[0x112C];
    int state_1228;
} World;

typedef struct {
    char pad00[0x32];
    unsigned short key;
} SortKey;

extern LevelData *D_0015B710;
extern World D_002F3D20;
extern char D_00171590[];
extern char D_001715C0[];

extern void *func_0D4FE0(int, int, const char *, int);
extern Asset *func_069970(int);
extern void func_0E9728(Transform *, const SourceInstance *);
extern float sqrtf(float);
extern void func_0EA938(Vec3 *, Transform *, Vec3 *);
extern int func_130FE0(SortKey *, SortKey *);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));
extern void func_0294D8(char *, Asset *, int);
extern void func_130EA8(void);

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_131740(void)
{
    SourceGroup *group, *end;
    SourceInstance *source;
    Group *out_group;
    Instance *instance, *start;
    Asset *asset;
    Model *model;
    CollisionBounds *bounds;
    Vec3 center, delta;
    float base_radius;
    float length_x, length_y, length_z, max_length;
    int count, remaining, bounds_id;

    D_002F3D20.instances = func_0D4FE0(D_0015B710->instance_count * sizeof(*instance),
                                       0, D_00171590, 0x16C);
    out_group = func_0D4FE0(D_0015B710->group_count * sizeof(*out_group),
                           0, D_00171590, 0x16F);
    D_002F3D20.groups = out_group;
    instance = D_002F3D20.instances;

    group = D_0015B710->groups;
    end = group + D_0015B710->group_count;
    for (; group != end; ++group) {
        if (group->object_id == -1)
            continue;
        start = instance;
        asset = func_069970(group->object_id);
        remaining = group->count;
        model = asset->model;
        source = group->instances;
        while (remaining > 0) {
            bounds = source->definition->bounds;
            func_0E9728(&instance->transform, source);
            instance->original_position = instance->transform.position;
            instance->bounds = bounds;
            instance->source = source;
            instance->flags = source->flags & 0xFE;
            instance->color = (source->color >> 1) & 0x7F7F7F7F;
            if (bounds) {
                instance->flags |= 0x40;
                center.x = (bounds->minimum.x + bounds->maximum.x) * 0.5f;
                center.y = (bounds->minimum.y + bounds->maximum.y) * 0.5f;
                center.z = (bounds->minimum.z + bounds->maximum.z) * 0.5f;
                delta.x = center.x - bounds->minimum.x;
                delta.y = center.y - bounds->minimum.y;
                delta.z = center.z - bounds->minimum.z;
                base_radius = Length(&delta);
                bounds_id = bounds->id;
                if (bounds_id < D_002F3D20.max_bounds_id)
                    bounds_id = D_002F3D20.max_bounds_id;
                D_002F3D20.max_bounds_id = bounds_id;
            } else {
                center.x = model->center.x * 0.01f;
                center.y = model->center.y * 0.01f;
                center.z = model->center.z * 0.01f;
                base_radius = model->radius * 0.01f;
            }

            length_x = Length(&instance->transform.axis[0]);
            length_y = Length(&instance->transform.axis[1]);
            length_z = Length(&instance->transform.axis[2]);
            max_length = length_z < length_y ? length_y : length_z;
            if (max_length < length_x)
                max_length = length_x;
            func_0EA938(&instance->center, &instance->transform, &center);
            instance->radius = max_length * base_radius;
            if (instance->flags & 0x40) {
                if (instance->radius < 6.0f)
                    instance->flags |= 0x80;
                instance->effect = D_001715C0;
            } else {
                instance->effect = 0;
            }
            instance->key = 0;
            ++instance;
            --remaining;
            source = (SourceInstance *)((char *)source + sizeof(*source)
                                      + source->extra_count * 8);
        }
        count = instance - start;
        if (count) {
            qsort(start, count, sizeof(*start),
                  (int (*)(const void *, const void *))func_130FE0);
            out_group->source = group;
            out_group->first = start;
            out_group->count = count;
            func_0294D8(out_group->model, asset, 0xFFFF);
            ++out_group;
        }
    }

    D_002F3D20.state_1228 = 0;
    D_002F3D20.instance_count = instance - D_002F3D20.instances;
    D_002F3D20.group_count = out_group - D_002F3D20.groups;
    func_130EA8();
}
