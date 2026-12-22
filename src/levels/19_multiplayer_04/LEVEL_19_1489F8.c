/* RAC5 role
 * Symbol: func_1489F8
 * Name: ResetPlacedActor
 * Kind: descriptive
 * Subsystem: Gameplay / Actors
 * Confidence: medium
 * Behavior: Puts a placed actor back into its start state: clears flags,
 *   sets its health value to 200 and rebuilds the collision flags of its
 *   handle from its class part. It calls func_048E40 with a radius of 2.5 for
 *   each of the two players that exist, at a point slightly below the actor.
 *   On levels 16 to 19 it finds one module of the level by its key and moves
 *   every item of that module out of a radius around the point. It ends by
 *   clearing two flags of the owner.
 * Evidence: func_113490 returns a player by index. D_001DE578 is the
 *   collision pool table indexed by the handle and D_001D16A0 is compared with
 *   16 to 19. The names of the four module keys are not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1489F8; one complete USA placement
 */

/* LEVEL_19.REL:0x1489F8 */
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
    char pad00[0xC];
    int hit;
    int touch;
    int extra;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Class;

typedef struct {
    unsigned short index;
    unsigned char pad02;
    unsigned char pool;
} Handle;

typedef struct {
    char pad00[0x64];
    int flags;
} Owner;

typedef struct {
    Owner *owner;
    char pad04[0x10];
    int target;
    char pad18[4];
    Handle handle;
    char pad20[4];
    float health;
} State;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    Class *type;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    int flags;
} Actor;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Entry;

typedef struct {
    char pad00[0x64];
    Entry *entries;
} Pool;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x44];
} Item;

typedef struct {
    char pad00[0xC];
    Item *items;
    char pad10[0x14];
    unsigned int key;
    char pad28[8];
    int count;
    char pad34[0x10];
} Module;

typedef struct {
    char pad00[0x34];
    Module *modules;
    unsigned int count;
} Level;

extern Pool D_001DE578[];
extern int D_001D16A0;
extern Level *D_001B5A20;

extern float sqrtf(float x);
extern void *func_113490(int index);
extern void func_048E40(void *player, float radius, Vec4 *point);

static __inline__ unsigned int CollisionFlags(Actor *actor)
{
    Part *part = &actor->type->parts[actor->part];
    unsigned int common = actor->flags & 0x1420;
    unsigned int plain = common | 1;
    unsigned int flags = common | 0x81;

    if (part->hit == 0)
        flags = plain;
    if (part->touch != 0)
        flags |= 0x100;
    if (part->extra != 0)
        flags |= 0x200;
    if (actor->type->kind == 1)
        flags |= 0x800;
    if ((unsigned int)actor->flags >> 3 & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ Entry *GetEntry(Handle *handle)
{
    return &D_001DE578[handle->pool].entries[handle->index];
}

static __inline__ void SetFlags(Handle *handle, unsigned int flags)
{
    if (handle->index != 0xFFFF)
        GetEntry(handle)->flags = flags;
}

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ Module *FindModule(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001B5A20->count; i++) {
        Module *module = &D_001B5A20->modules[i];

        if (module->key == key)
            return module;
    }
    return 0;
}

static __inline__ void PushAway(Vec3 *point, const Vec3 *center, float radius)
{
    float px = point->x;
    float py = point->y;
    float cx = center->x;
    float cy = center->y;
    float pz = point->z;
    float cz = center->z;
    float x = px - cx;
    float y = py - cy;
    float z = pz - cz;
    float square = x * x + y * y + z * z;

    if (square >= radius * radius)
        return;
    if (square < 1.0000001111620804e-06f) {
        point->y += radius;
    } else {
        float scale = radius * (1.0f / sqrtf(square));

        point->x = cx + x * scale;
        point->y = cy + y * scale;
        point->z = cz + z * scale;
    }
}

void func_1489F8(Actor *actor)
{
    State *state = actor->state;
    Vec4 point;
    Module *module;
    Item *item;
    Item *end;
    float extra;
    unsigned int i;

    actor->flags &= ~0x20;
    actor->mode = 0;
    state->health = 200.0f;
    state->target = 0;
    SetFlags(&state->handle, CollisionFlags(actor));
    Copy4(&point, &actor->pos);
    point.y += -0.30000001192092896f;
    for (i = 0; i < 2; i++) {
        void *player = func_113490(i);

        if (player != 0)
            func_048E40(player, 2.5f, &point);
    }
    module = 0;
    if (D_001D16A0 == 16) {
        module = FindModule(0x4384E09E);
        extra = 0.4000000059604645f;
    } else if (D_001D16A0 == 17) {
        module = FindModule(0xC9B607EE);
        extra = 0.5f;
    } else if (D_001D16A0 == 18) {
        module = FindModule(0x30F6A9B1);
        extra = 1.7999999523162842f;
    } else if (D_001D16A0 == 19) {
        module = FindModule(0x653D696A);
        extra = 1.0f;
    } else {
        extra = 0.0f;
    }
    item = module->items;
    end = item + module->count;
    if (item != end) {
        float radius = extra + 2.5f;

        do {
            PushAway(&item->pos, (Vec3 *)&point, radius);
            item++;
        } while (item != end);
    }
    state->owner->flags &= ~0x10;
    state->owner->flags &= ~0x20;
}
