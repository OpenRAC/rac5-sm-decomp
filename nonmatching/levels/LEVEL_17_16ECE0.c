/* USA LEVEL_17.REL:0x16ECE0, target refresh and state selection. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Definition {
    char pad00[0x24];
    unsigned int tag;
} Definition;

struct Region;
typedef struct Object Object;

typedef struct Info {
    char pad00[0x2C];
    struct Region *region;
    void *controller;
} Info;

typedef struct State {
    char *player;
    char pad04[0x4C];
    Object *target;
    unsigned char index;
} State;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Definition *definition;
    char pad44;
    unsigned char mode;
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

extern World *D_001B1894;
extern int func_037C08(char *);
extern int func_076C28(struct Region *, const float *);
extern Near *func_111F10(float *, float *);
extern int func_02EB80(void *, void *, char *, void *, unsigned char, void *, float, float);

static __inline__ float distance_xz(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;
    return x * x + z * z;
}

static __inline__ float distance_xyz(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return x * x + y * y + z * z;
}

int func_16ECE0(Object *object)
{
    State *state = object->state;
    Info *info = object->info;
    Object *target = state->target;
    float distance;
    int result;

    if (target && target->definition->tag == 0xC9B607EE) {
        if (target->mode != 3 || !(target->flags & 1))
            state->target = 0;
    } else if (state->target) {
        if (func_037C08(state->target->state->player) ||
            !func_076C28(info->region, &state->target->pos.x)) {
            state->target = 0;
        }
    }
    if (!state->target) {
        State *scan = object->state;
        Info *region_info = object->info;
        Object *entry, *end, *best;
        Near *near;
        float limit = 100.0f;
        Vec3 pos;

        target = scan->target;
        if (target && target->definition->tag == 0xC9B607EE) {
            if (target->mode != 3)
                scan->target = 0;
            if (scan->target)
                goto selected;
        }
        entry = D_001B1894->entries;
        end = entry + D_001B1894->count;
        best = 0;
        for (; entry != end; ++entry) {
            if ((entry->flags & 1) && entry->mode == 3) {
                distance = distance_xz(&entry->pos, &object->pos);
                if (distance < limit) {
                    limit = distance;
                    best = entry;
                }
            }
        }
        if (best) {
            scan->target = best;
        } else {
            if (scan->target) {
                if (func_037C08(scan->target->state->player) ||
                    !func_076C28(region_info->region, &scan->target->pos.x) ||
                    625.0f < distance_xyz(&object->pos, &scan->target->pos)) {
                    scan->target = 0;
                }
            }
            if (!scan->target) {
                near = func_111F10(&object->pos.x, &distance);
                if (near) {
                    pos = near->pos;
                    if (func_076C28(region_info->region, &pos.x) && !(625.0f < distance))
                        scan->target = near->owner;
                }
            }
        }
    }
selected:
    if (!state->target)
        return 3;
    result = func_02EB80(info, object, (char *)state->target, info->controller,
                         state->index, 0, 0.9f, 1.85f);
    if (result)
        return result == 2 && object->timer <= 0.0f ? 14 : 15;
    distance = distance_xz(&object->pos, &state->target->pos);
    if (object->mode == 9)
        return 36.0f < distance ? 9 : 10;
    return distance < 64.0f ? 11 : 8;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 960/996 bytes and 246 differing words. First difference at +0x0.
 * Recover the two state pointer lifetimes and the original position copy into the region query.
 */
