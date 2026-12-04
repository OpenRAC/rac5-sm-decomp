/* USA LEVEL_17.REL:0x16F0C8, find a target or refresh the collision slot. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Variant {
    char pad00[0xC];
    int flags0, flags1, flags2;
    char pad18[0x1C];
} Variant;

typedef struct Definition {
    char pad00[4];
    Variant *variants;
    char pad08[0x1C];
    unsigned int tag;
    char pad28[0x17];
    unsigned char mode;
} Definition;

struct Region;
typedef struct Object Object;

typedef struct Option {
    char pad00[0x19];
    unsigned char wait;
    char pad1A[2];
} Option;

typedef struct Controller {
    char pad00[0x58];
    Option *options;
} Controller;

typedef struct Info {
    char pad00[0x2C];
    struct Region *region;
    Controller *controller;
} Info;

typedef struct Collision {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    Object *owner;
    Vec3 lower, upper;
    unsigned char preferred_pool;
    char pad21;
    unsigned short flags;
} Collision;

typedef struct State {
    char *player;
    char pad04[0x18];
    Collision collision;
    char pad40[0x10];
    Object *target;
    unsigned char index;
} State;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    float pos_w;
    Definition *definition;
    unsigned char variant, mode;
    char pad46[0xE];
    Info *info;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
    char pad74[0xC];
};

typedef struct Near {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x560];
    Object *owner;
} Near;

typedef struct World {
    char pad00[0xC];
    Object *entries;
    char pad10[0x20];
    int count;
} World;

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern World *D_001B1894;
extern float D_001B5CA0;
extern float D_001C9FE8[];
extern Pool D_001CF6F8[];
extern int func_037C08(char *);
extern int func_076C28(struct Region *, const float *);
extern Near *func_111F10(float *, float *);
/* Retail forwards the result of the final collision call in func_02D7F8. */
extern int func_02D7F8(float, char *, char *, float *, unsigned long);
extern void func_086E80(Pool *, unsigned int);
extern void func_086898(Pool *, Collision *, Vec3 *, Vec3 *, unsigned int);
extern int func_0704F0(Object *);
extern void func_0703D8(Object *, unsigned int, float, int, int, float);
extern void func_16E838(Object *, int, int);

static __inline__ int acquire(Object *object, State *state, Info *info)
{
    Object *target = state->target;
    Object *entry, *end, *best;
    Vec3 local;
    Near *near;
    float limit = 100.0f;
    float distance;

    if (target && target->definition->tag == 0xC9B607EE) {
        if (target->mode != 3)
            state->target = 0;
        if (state->target)
            return 1;
    }
    entry = D_001B1894->entries;
    end = entry + D_001B1894->count;
    best = 0;
    for (; entry != end; ++entry) {
        if ((entry->flags & 1) && entry->mode == 3) {
            float x = entry->pos.x - object->pos.x;
            float z = entry->pos.z - object->pos.z;

            distance = x * x + z * z;
            if (distance < limit) {
                limit = distance;
                best = entry;
            }
        }
    }
    if (best) {
        state->target = best;
        return 1;
    }
    if (state->target) {
        if (!func_037C08(state->target->state->player) &&
            func_076C28(info->region, &state->target->pos.x)) {
            float x = object->pos.x - state->target->pos.x;
            float y = object->pos.y - state->target->pos.y;
            float z = object->pos.z - state->target->pos.z;

            if (625.0f < x * x + y * y + z * z)
                state->target = 0;
        } else {
            state->target = 0;
        }
        if (state->target)
            return 1;
    }
    near = func_111F10(&object->pos.x, &distance);
    if (near) {
        local = near->pos;
        if (func_076C28(info->region, &local.x) && distance <= 625.0f) {
            state->target = near->owner;
            return 1;
        }
    }
    return 0;
}

void func_16F0C8(Object *object)
{
    State *state = object->state;
    Info *info = object->info;
    int mode = 2;

    if (acquire(object, state, info)) {
        mode = 5;
    } else if (!(object->timer <= 0.0f)) {
        if (info->controller->options[state->index].wait == 1) {
            mode = 4;
        } else {
            Collision *collision = &state->collision;
            Object *owner;
            Definition *definition;
            Variant *variant;
            unsigned int flags;
            unsigned char pool;
            Vec3 lower, upper;
            int result;

            result = func_02D7F8(D_001B5CA0, (char *)info, (char *)object,
                                 D_001C9FE8, 0);
            owner = collision->owner;
            lower.x = collision->lower.x + owner->pos.x;
            lower.y = collision->lower.y + owner->pos.y;
            lower.z = collision->lower.z + owner->pos.z;
            upper.x = collision->upper.x + owner->pos.x;
            upper.y = collision->upper.y + owner->pos.y;
            upper.z = collision->upper.z + owner->pos.z;
            definition = owner->definition;
            variant = definition->variants + owner->variant;
            flags = (owner->flags & 0x1420) | 1;
            if (variant->flags0)
                flags |= 0x80;
            if (variant->flags1)
                flags |= 0x100;
            if (variant->flags2)
                flags |= 0x200;
            if (definition->mode == 1)
                flags |= 0x800;
            if (owner->flags & 8)
                flags |= 0x400;
            flags |= collision->flags;
            pool = collision->preferred_pool;
            if (collision->handle != 0xFFFF) {
                func_086E80(&D_001CF6F8[collision->pool], collision->handle);
                collision->handle = 0xFFFF;
            }
            collision->pool = pool;
            func_086898(&D_001CF6F8[pool], collision, &lower, &upper, flags);
            if (result == 1) {
                if (func_0704F0(object) != 11)
                    func_0703D8(object, 11, 0.25f, 0, 1, 0.0f);
                return;
            }
        }
    }
    func_16E838(object, object->mode, mode);
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1124/1196 bytes and 297 differing words. First difference at +0x0.
 * Reconcile the 02D7F8 return declaration and the local position copy before retrying the pool update.
 */
