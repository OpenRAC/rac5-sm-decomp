/* USA LEVEL_08.REL 0x1C1FA0.
 * Profile pinned linked 1176/1212 bytes.
 * 290 differing words, starting at +0x0.
 * Next trial. Have the coordinator review the conflicting return contract at
 * 01AE08. Restore the single retail wrapper call after that review, then
 * remeasure the planar vectors and named sqrtf sites.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Actor Actor;

typedef struct {
    Actor *actor;
    char reserved[0x18];
} Member;

typedef struct {
    char reserved[0x58];
    Member *members;
} Group;

typedef struct {
    float x, z;
    char reserved08[0x28];
    Group *group;
    char reserved34[9];
    unsigned char solver;
    char reserved3E[2];
    void *alternate;
    void *volume;
} Settings;

typedef struct {
    unsigned short handle;
    unsigned char reserved02, region;
    Actor *target;
    Vec3 min_offset, max_offset;
    unsigned char next_region, reserved21;
    unsigned short flags;
} Proxy;

typedef struct {
    char reserved[0xC];
    unsigned int flags80, flags100, flags200;
    char reserved18[0x1C];
} Shape;

typedef struct {
    char reserved[4];
    Shape *shapes;
    char reserved08[0x37];
    unsigned char flags800;
} Class;

struct Actor {
    char reserved[0x20];
    Vec3 forward;
    char reserved2C[4];
    Vec3 position;
    char reserved3C[4];
    Class *class_data;
    unsigned char variant, mode;
    char reserved46[0xE];
    Settings *settings;
    Proxy *proxy;
    char reserved5C[8];
    unsigned int flags;
    char reserved68[8];
    float timer;
};

typedef struct {
    char reserved[0x68];
} Region;

extern float D_002574C0;
extern float D_00251E68[], D_002716D8[];
extern Region D_0027E978[];

extern char *func_01ACA0(void);
extern int func_08C780(void *, const void *);
extern int func_030FC0(Settings *, Actor *, float *, Vec3 *, int);
extern void func_0308E8(float, Settings *, Actor *, float *, unsigned long);
extern int func_1C10C8(Actor *);
extern void func_1C1258(Actor *, int, int);
extern int func_1C1E88(Actor *);
extern void func_09D778(Region *, unsigned int);
extern void func_09D190(Region *, Proxy *, Vec3 *, Vec3 *, unsigned int);
extern float sqrtf(float);

void func_1C1FA0(Actor *actor)
{
    Settings *settings = actor->settings;
    Proxy *proxy = actor->proxy;
    const Vec3 *reference;
    Actor *target;
    Shape *shape;
    Group *group;
    Class *class_data;
    Vec3 min, max;
    float dx, dz, squared, inverse, distance;
    unsigned int flags, i;
    unsigned char region;
    int mode;

    /* The retail wrapper at 01AE08 forwards this predicate result. */
    if ((unsigned char)func_08C780(settings->volume, func_01ACA0()) != 1) {
        mode = settings->alternate != 0 ? 17 : 3;
        func_1C1258(actor, actor->mode, mode);
        return;
    }
    if (actor->timer <= 0.0f) {
        mode = func_1C10C8(actor);
        func_1C1258(actor, actor->mode, mode);
        return;
    }

    reference = (const Vec3 *)func_01ACA0();
    settings->x = reference->x;
    settings->z = reference->z;
    if (settings->solver != 0) {
        func_0308E8(D_002574C0, settings, actor, D_002716D8, 0);
    } else {
        func_030FC0(settings, actor, D_00251E68, &actor->forward, 0);
    }

    target = proxy->target;
    min.x = proxy->min_offset.x + target->position.x;
    min.y = proxy->min_offset.y + target->position.y;
    min.z = proxy->min_offset.z + target->position.z;
    max.x = proxy->max_offset.x + target->position.x;
    max.y = proxy->max_offset.y + target->position.y;
    max.z = proxy->max_offset.z + target->position.z;
    class_data = target->class_data;
    shape = &class_data->shapes[target->variant];
    flags = (target->flags & 0x1420u) | 1;
    if (shape->flags80 != 0) {
        flags |= 0x80;
    }
    if (shape->flags100 != 0) {
        flags |= 0x100;
    }
    if (shape->flags200 != 0) {
        flags |= 0x200;
    }
    if (class_data->flags800 == 1) {
        flags |= 0x800;
    }
    if (target->flags & 8) {
        flags |= 0x400;
    }

    region = proxy->next_region;
    flags |= proxy->flags;
    if (proxy->handle != 0xFFFF) {
        func_09D778(&D_0027E978[proxy->region], proxy->handle);
        proxy->handle = 0xFFFF;
    }
    proxy->region = region;
    func_09D190(&D_0027E978[region], proxy, &min, &max, flags);
    if (func_1C1E88(actor) != 0) {
        func_1C1258(actor, actor->mode, 11);
        return;
    }

    reference = (const Vec3 *)func_01ACA0();
    dx = reference->x - actor->position.x;
    dz = reference->z - actor->position.z;
    squared = dx * dx + dz * dz;
    if (!(squared < 2.384185791015625e-7f)) {
        inverse = 1.0f / sqrtf(squared);
        dx *= inverse;
        dz *= inverse;
    }
    if (dx * actor->forward.x + dz * actor->forward.z <= 0.0f) {
        func_1C1258(actor, actor->mode, 10);
    }

    group = settings->group;
    if (group == 0) {
        return;
    }
    class_data = actor->class_data;
    for (i = 0; i < 12; ++i) {
        target = group->members[i].actor;
        if (target != 0 && target->class_data == class_data && target->mode == 15) {
            dx = target->position.x - actor->position.x;
            dz = target->position.z - actor->position.z;
            squared = dx * dx + dz * dz;
            distance = 0.0f;
            if (!(squared < 2.384185791015625e-7f)) {
                distance = sqrtf(squared);
                inverse = 1.0f / distance;
                dx *= inverse;
                dz *= inverse;
            }
            if (distance < 2.5f && 0.7f <= dx * actor->forward.x + dz * actor->forward.z) {
                func_1C1258(actor, actor->mode, 10);
                return;
            }
        }
    }
}
