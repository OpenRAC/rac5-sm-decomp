/* USA LEVEL_17.REL:0x15CC50, reset the actor and displace nearby objects. */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;

typedef struct Variant {
    char pad00[0xC];
    int feature0, feature1, feature2;
    char pad18[0x1C];
} Variant;

typedef struct Definition {
    char pad00[4];
    Variant *variants;
    char pad08[4];
    Object *instances;
    char pad10[0x14];
    unsigned int tag;
    char pad28[8];
    unsigned int count;
    char pad34[0xB];
    unsigned char mode;
    char pad40[4];
} Definition;

typedef struct World {
    char pad00[0x34];
    Definition *definitions;
    unsigned int count;
} World;

typedef struct State {
    char pad00[0x28];
    int active;
    char pad2C[4];
    unsigned short handle;
    char pad32;
    unsigned char pool;
    char pad34[4];
    float timer;
} State;

struct Object {
    char pad00[0x30];
    Vec4 pos;
    Definition *definition;
    unsigned char variant, mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0x18];
};

typedef struct Slot {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Slot;

typedef struct Pool {
    Slot *slots;
    char pad04[0x64];
} Pool;

extern int D_001C3920;
extern World *D_001A7EA0;
extern Pool D_001CF75C[];
extern char D_001D5390[];
extern void func_049410(char *, Vec4 *, float);
extern float sqrtf(float);

static __inline__ Definition *find(unsigned int tag)
{
    unsigned int i;
    Definition *entry = D_001A7EA0->definitions;

    for (i = 0; i < D_001A7EA0->count; ++i, ++entry)
        if (entry->tag == tag)
            return entry;
    return 0;
}

void func_15CC50(Object *object)
{
    State *state = object->state;
    Definition *def = object->definition;
    Variant *variant = &def->variants[object->variant];
    unsigned int flags;
    Definition *group = 0;
    Object *entry, *limit;
    Vec4 origin;
    float radius = 0.0f;

    object->mode = 0;
    object->flags &= ~0x20U;
    state->timer = 200.0f;
    state->active = 0;
    flags = (object->flags & 0x1420) | 1;
    if (variant->feature0)
        flags |= 0x80;
    if (variant->feature1)
        flags |= 0x100;
    if (variant->feature2)
        flags |= 0x200;
    if (def->mode == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (state->handle != 0xFFFF)
        D_001CF75C[state->pool].slots[state->handle].flags = flags;
    origin = object->pos;
    origin.y -= 0.3f;
    func_049410(D_001D5390, &origin, 2.5f);
    if (D_001C3920 == 0x10) {
        group = find(0x4384E09E);
        radius = 0.4f;
    } else if (D_001C3920 == 0x11) {
        group = find(0xC9B607EE);
        radius = 0.5f;
    } else if (D_001C3920 == 0x12) {
        group = find(0x30F6A9B1);
        radius = 1.8f;
    } else if (D_001C3920 == 0x13) {
        group = find(0x653D696A);
        radius = 1.0f;
    }
    /* Retail uses the lookup result unchecked. */
    entry = group->instances;
    limit = entry + group->count;
    radius += 2.5f;
    for (; entry != limit; ++entry) {
        float x = entry->pos.x - origin.x;
        float y = entry->pos.y - origin.y;
        float z = entry->pos.z - origin.z;
        float distance = x * x + y * y + z * z;

        if (distance < radius * radius) {
            if (distance < 1.0000001e-6f) {
                entry->pos.y += radius;
            } else {
                float scale = radius * (1.0f / sqrtf(distance));

                entry->pos.z = origin.z + z * scale;
                entry->pos.x = origin.x + x * scale;
                entry->pos.y = origin.y + y * scale;
            }
        }
    }
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1036/1116 bytes and 277 differing words. First difference at +0x0.
 * Identify independent controls for the effect descriptor and the slot pool, then recover the class-search register lifetimes.
 */
