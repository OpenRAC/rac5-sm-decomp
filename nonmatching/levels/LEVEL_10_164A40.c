typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float w;
} Vec4;

typedef struct Actor Actor;
typedef struct Bounds Bounds;
typedef struct Steering Steering;

typedef struct {
    unsigned char pad_00[0xC];
    int thin;
    int flag_100;
    int flag_200;
    unsigned char pad_18[0x1C];
} TypeEntry;

typedef struct {
    unsigned char pad_00[4];
    TypeEntry *entries;
    unsigned char pad_08[0x37];
    unsigned char flag_800;
} ActorType;

struct Bounds {
    unsigned short handle;
    unsigned char pad_02;
    unsigned char pool_index;
    Actor *target;
    Vec3 lower;
    Vec3 upper;
    unsigned char next_pool_index;
    unsigned char pad_21;
    unsigned short flags;
    unsigned char pad_24[0x28];
    Actor *linked;
    float timer;
    float heading_result;
};

struct Steering {
    float x, z;
    float velocity_x, velocity_z;
};

struct Actor {
    unsigned char pad_00[0x30];
    Vec3 position;
    unsigned char pad_3C[4];
    ActorType *type;
    unsigned char type_index;
    unsigned char mode;
    unsigned char pad_46[0xE];
    Steering *steering;
    Bounds *bounds;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned int colour;
};

extern char D_00238AF8[][0x68];
extern float D_002167C0;
extern float D_00228F28[];
extern float D_00228F34[];
extern int D_00218318;

extern void func_02FD88(float amount, char *out, char *actor, float *preset,
                        unsigned long flags);
extern void func_019938(Vec4 *position);
extern int func_030D70(Steering *steering, float *position, int check);
extern float func_0134B0(Actor *actor, float *velocity_x, float *velocity_z,
                         float *preset);
extern void func_095BC8(char *pool, unsigned int handle);
extern void func_0955E0(char *pool, Bounds *bounds, Vec3 *lower, Vec3 *upper,
                         unsigned int flags);
extern void func_074618(char *actor, int amount);

static inline void register_bounds(Bounds *bounds)
{
    Vec3 lower, upper;
    unsigned int flags;
    unsigned int index;
    Actor *target = bounds->target;
    ActorType *type;
    TypeEntry *entry;

    lower.x = bounds->lower.x + target->position.x;
    lower.y = bounds->lower.y + target->position.y;
    lower.z = bounds->lower.z + target->position.z;
    upper.x = bounds->upper.x + target->position.x;
    upper.y = bounds->upper.y + target->position.y;
    upper.z = bounds->upper.z + target->position.z;

    type = target->type;
    entry = &type->entries[target->type_index];
    flags = (target->flags & 0x1420) | 1;
    if (entry->thin != 0)
        flags |= 0x80;
    if (entry->flag_100 != 0)
        flags |= 0x100;
    if (entry->flag_200 != 0)
        flags |= 0x200;
    if (type->flag_800 == 1)
        flags |= 0x800;
    if (target->flags & 8)
        flags |= 0x400;
    flags |= bounds->flags;

    index = bounds->next_pool_index;
    if (bounds->handle != 0xFFFF) {
        func_095BC8(D_00238AF8[bounds->pool_index], bounds->handle);
        bounds->handle = 0xFFFF;
    }
    bounds->pool_index = index;
    func_0955E0(D_00238AF8[index], bounds, &lower, &upper, flags);
}

void func_164A40(Actor *actor)
{
    Bounds *bounds = actor->bounds;
    Steering *steering = actor->steering;
    Actor *linked;

    if (0.0f <= bounds->timer)
        bounds->timer -= 1.0f;

    linked = bounds->linked;
    if (linked != 0)
        linked->flags = (linked->flags & ~0x20u) | (((actor->flags >> 9) ^ 1) & 1) << 5;

    switch (actor->mode) {
    case 1:
        func_02FD88(D_002167C0, (char *)steering, (char *)actor, D_00228F28, 2);
        register_bounds(bounds);
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        bounds->heading_result = func_0134B0(actor, &steering->velocity_x,
                                             &steering->velocity_z, D_00228F34);
        break;
    case 3: {
        Vec4 position;
        func_019938(&position);
        func_030D70(steering, &position.position.x, 0);
        steering->x = position.position.x;
        steering->z = position.position.z;
        func_02FD88(D_002167C0, (char *)steering, (char *)actor, D_00228F28, 0);
        register_bounds(bounds);
        break;
    }
    case 7:
        register_bounds(bounds);
        break;
    case 9:
        func_074618((char *)actor, D_00218318);
        if ((actor->flags & 6) == 0 && bounds->linked != 0) {
            bounds->linked->flags |= 0x40;
            bounds->linked->colour = actor->colour;
        }
        break;
    default:
        break;
    }
}

/*
 * USA LEVEL_10.REL 0x164A40 to 0x164F94 exclusive.
 * Pinned GNU EE trial, -O2 -G0, with the SN linker.
 * 1316 of 1364 code bytes, 315 differing words, first at +0x0.
 * Packed switch table has 8 differing words, first at +0x4.
 * Recover the case 3 bounds-check and spawn lifetimes from its callers and compare the first divergent block.
 */
