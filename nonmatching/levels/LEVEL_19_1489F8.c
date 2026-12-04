/* USA LEVEL_19:0x1489F8. Clears the object's active flags, updates its
 * collision entry and pushes nearby members of the selected class aside.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Point;
typedef struct {
    char pad00[0xc];
    int collision_a, collision_b, collision_c;
    char pad18[0x1c];
} Shape;
typedef struct Actor Actor;
typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[4];
    Actor *actors;
    char pad10[0x14];
    unsigned int key;
    char pad28[8];
    unsigned int count;
    char pad34[0xb];
    unsigned char mode;
    char pad40[4];
} Class;
typedef struct { char pad00[0x34]; Class *entries; unsigned int count; } Catalogue;
typedef struct {
    Actor *parent;
    char pad04[0x10];
    int mode;
    char pad18[4];
    unsigned short handle;
    char pad1e;
    unsigned char arena;
    char pad20[4];
    float timer;
} State;
struct Actor {
    char pad00[0x30];
    Point position;
    Class *type;
    unsigned char shape, mode;
    char pad46[0x12];
    State *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[0x18];
};
typedef struct { char pad[8]; unsigned short mask; char pad0a[6]; } Collision;
typedef struct { char pad00[0x64]; Collision *entries; } Arena;

extern Catalogue *D_001B5A20;
extern Arena D_001DE578[];
extern int D_001D16A0;
extern void *func_113490(int);
extern void func_048E40(float, void *, Vec3 *);

static __inline__ Class *Find(unsigned int key)
{
    unsigned int i;
    Class *entry = D_001B5A20->entries;
    for (i = 0; i < D_001B5A20->count; ++i, ++entry)
        if (entry->key == key)
            return entry;
    return 0;
}

void func_1489F8(void *object)
{
    Actor *actor = object;
    State *state = actor->state;
    Shape *shape;
    unsigned short mask;
    Class *type;
    Point origin;
    float radius;
    int i;

    actor->mode = 0;
    actor->flags &= ~0x20u;
    state->timer = 200.0f;
    state->mode = 0;
    shape = &actor->type->shapes[actor->shape];
    mask = (actor->flags & 0x1420u) | 1;
    if (shape->collision_a)
        mask |= 0x80;
    if (shape->collision_b)
        mask |= 0x100;
    if (shape->collision_c)
        mask |= 0x200;
    if (actor->type->mode == 1)
        mask |= 0x800;
    if (actor->flags & 8)
        mask |= 0x400;
    if (state->handle != 0xffffu)
        D_001DE578[state->arena].entries[state->handle].mask = mask;

    origin = actor->position;
    origin.xyz.y -= 0.3f;
    for (i = 0; i < 2; ++i) {
        void *rider = func_113490(i);
        if (rider)
            func_048E40(2.5f, rider, &origin.xyz);
    }
    switch (D_001D16A0) {
    case 0x10: type = Find(0x4384e09eu); radius = 0.4f; break;
    case 0x11: type = Find(0xc9b607eeu); radius = 0.5f; break;
    case 0x12: type = Find(0x30f6a9b1u); radius = 1.8f; break;
    case 0x13: type = Find(0x653d696au); radius = 1.0f; break;
    default: type = 0; radius = 0.0f; break;
    }

    {
        /* The retail fallback reads the same offsets from address zero. */
        Actor *p = *(Actor **)((unsigned long)type + 0xc);
        Actor *end = p + *(unsigned int *)((unsigned long)type + 0x30);
        radius += 2.5f;
        for (; p != end; ++p) {
            float x = p->position.xyz.x - origin.xyz.x;
            float y = p->position.xyz.y - origin.xyz.y;
            float z = p->position.xyz.z - origin.xyz.z;
            float d = x * x + y * y + z * z;
            if (d < radius * radius) {
                if (d < 1.0000001e-6f) {
                    p->position.xyz.y += radius;
                } else {
                    float scale = radius * (1.0f / __builtin_sqrtf(d));
                    p->position.xyz.z = origin.xyz.z + z * scale;
                    p->position.xyz.x = origin.xyz.x + x * scale;
                    p->position.xyz.y = origin.xyz.y + y * scale;
                }
            }
        }
    }
    state->parent->flags &= ~0x10u;
    state->parent->flags &= ~0x20u;
}

/* Local comparison with gnu-ee-trial-divpad-blockmove.
 * LEVEL_19 1140/1192 bytes, 290 differing words, first at +0x0.
 * Reopening condition
 * Trace the class-scan exits and recover the original overlap of target and
 * direction lifetimes.
 */
