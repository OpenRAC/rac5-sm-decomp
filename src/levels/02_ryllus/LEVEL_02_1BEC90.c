/* RAC5 role
 * Symbol: func_1BEC90
 * Name: JoinRazorbackGroup
 * Kind: descriptive
 * Subsystem: Level 02 / Razorback
 * Confidence: medium
 * Behavior: Registers an active enemy in the world and in its group. It adds
 *   the enemy's bounding box, moved to its position, to the collision grid
 *   with flags derived from the model part and the object flags. When the
 *   settings name a group object it claims a member slot there and stores the
 *   slot number. It clears the link in the settings, and in modes 1, 3 and 4
 *   it sets flag 4 of the claimed slot.
 * Evidence: Razorback::activate uses this function as the fallback when the
 *   enemy has no link object. func_09B940 adds an entry to a grid cell and
 *   func_181020 returns the index of the owner in the twelve-slot table of the
 *   group object. The meaning of flag 4 of a slot is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BEC90; one complete USA placement
 */

/* LEVEL_02.REL:0x1BEC90 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    void *owner;
    int extra;
    char pad08[0x10];
    unsigned char flags;
    char pad19[3];
} Member;

typedef struct Actor Actor;

typedef struct {
    char pad00[0x34];
    Actor *group;
    int link;
} Settings;

typedef struct {
    unsigned short slot;
    char pad02;
    unsigned char active_pool;
    Actor *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad21;
    unsigned short extra_flags;
} Bounds;

typedef struct {
    char pad00[0x44];
    Bounds bounds;
    char pad68[0x28];
    unsigned char member;
} State;

struct Actor {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Settings *settings;
    union {
        State *state;
        Member *members;
    } data;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern Pool D_00246BF8[];

extern void func_09B940(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_181020(Actor *group, Actor *actor, int settings, float first, float second);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ unsigned int GetFlags(Actor *actor)
{
    Part *part = &actor->model->parts[actor->part];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->option0C == 0) {
        flags = plain;
    }
    if (part->option10 != 0) {
        flags |= 0x100;
    }
    if (part->option14 != 0) {
        flags |= 0x200;
    }
    if (actor->model->kind == 1) {
        flags |= 0x800;
    }
    if ((actor->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ void AddToGrid(Bounds *bounds)
{
    Actor *owner = bounds->owner;
    Vec3 low;
    Vec3 high;
    unsigned int flags;
    unsigned char pool;

    Add(&low, &bounds->low, &owner->position);
    Add(&high, &bounds->high, &owner->position);
    flags = GetFlags(owner);
    pool = bounds->pool;
    bounds->active_pool = pool;
    func_09B940(&D_00246BF8[pool], &bounds->slot, &low, &high, flags | bounds->extra_flags);
}

void func_1BEC90(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->data.state;
    Actor *group;

    AddToGrid(&state->bounds);
    group = settings->group;
    if (group != 0) {
        state->member = func_181020(group, actor, (int)settings, 1.0f, 1.0f);
    }
    settings->link = 0;
    if (group != 0 && (actor->mode == 4 || actor->mode == 1 || actor->mode == 3)) {
        Member *member = &settings->group->data.members[state->member];

        member->flags |= 4;
    }
}
