/* RAC5 role
 * Symbol: func_16EFC8
 * Name: ActivateRobotHeadMP
 * Kind: descriptive
 * Subsystem: Objects / RobotHeadMP
 * Confidence: high
 * Behavior: Activates a multiplayer robot head. It clears the runtime
 *   record, installs the release callback, derives the local bounds and
 *   registers them in the collision pool with flags taken from the model part,
 *   and sets the tint of the part to 0.5. When a registrar owner is set it
 *   requests a slot from it; when a link is set as well it reads the active
 *   distance from the current tuning entry, sets the recovery time to 1.5 and
 *   returns 1. In all other cases it returns 0.
 * Evidence: This is the activate callback of the class RobotHeadMP. The same
 *   registration code follows the accepted func_170868, and func_14AF78
 *   receives that function as the transition callback. D_001CECD0 is indexed
 *   with the level number in D_001D04A0 minus 16. The meaning of the link word
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16EFC8; one complete USA placement
 */

/* LEVEL_16.REL:0x16EFC8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0xC];
    int solid;
    int mask1;
    int mask2;
    unsigned char reserved_18[0x10];
    float tint;
    unsigned char reserved_2C[8];
} ModelPart;

typedef struct {
    unsigned char reserved_00[4];
    ModelPart *parts;
    unsigned char reserved_08[0x37];
    unsigned char type;
} Model;

typedef struct {
    unsigned char reserved_00[0xDC];
    void (*release)(void *actor);
} Callbacks;

typedef struct {
    unsigned char reserved_00[0x2C];
    int linked;
    struct RegistrarOwner *registrar_owner;
} Config;

typedef struct Actor Actor;

typedef struct {
    unsigned char reserved_00[3];
    unsigned char activeRegion;
    Actor *owner;
    Vec3 minOffset;
    Vec3 maxOffset;
    unsigned char region;
    unsigned char reserved_21;
    unsigned short extraFlags;
} Query;

typedef struct {
    Query query;
    unsigned char reserved_24[0x3C];
    float distance;
    float recovery_time;
    unsigned char slot_index;
    unsigned char reserved_69[3];
} Runtime;

struct Actor {
    unsigned char reserved_00[0x30];
    Vec3 position;
    unsigned char reserved_3C[4];
    Model *model;
    unsigned char part;
    unsigned char reserved_45[3];
    Callbacks *callbacks;
    unsigned char reserved_4C[8];
    Config *config;
    Runtime *runtime;
    unsigned char reserved_5C[8];
    unsigned int flags;
    unsigned char reserved_68[0x10];
    unsigned int mode_bits;
};

typedef struct {
    float distance;
    unsigned char reserved_04[0x1C];
} Tuning;

typedef struct {
    unsigned char data[0x68];
} Region;

extern int D_001D04A0;
extern Tuning D_001CECD0[];
extern Region D_001DE3F8[];

extern void *memset(void *s, int c, unsigned int n);
extern void func_012DD0(Query *query, Actor *actor, int mode, int extra);
extern void func_085E58(Region *region, Query *query, Vec3 *min, Vec3 *max,
                        unsigned int flags);
extern int func_02D7E0(Config *config, Actor *actor);
extern int func_14AF78(struct RegistrarOwner *owner, void *actor, void *config,
                       void *get_target, void *start_transition, float a, float b);
extern void *func_16EFB8(void *actor);
extern void func_170868(void *actor);
extern void func_1706F8(void *actor);

static __inline__ void add_position(Vec3 *out, const Vec3 *offset, const Vec3 *position)
{
    out->x = offset->x + position->x;
    out->y = offset->y + position->y;
    out->z = offset->z + position->z;
}

static __inline__ void register_query(Query *query)
{
    Actor *owner;
    Model *model;
    ModelPart *part;
    Vec3 min, max;
    unsigned int flags;
    unsigned char region;

    owner = query->owner;
    add_position(&min, &query->minOffset, &owner->position);
    add_position(&max, &query->maxOffset, &owner->position);
    model = owner->model;
    part = &model->parts[owner->part];
    flags = (owner->flags & 0x1420u) | 1u | (part->solid ? 0x80u : 0u);
    if (part->mask1)
        flags |= 0x100u;
    if (part->mask2)
        flags |= 0x200u;
    if (model->type == 1)
        flags |= 0x800u;
    if ((owner->flags >> 3) & 1u)
        flags |= 0x400u;
    region = query->region;
    query->activeRegion = region;
    func_085E58(&D_001DE3F8[region], query, &min, &max, flags | query->extraFlags);
}

int func_16EFC8(Actor *actor)
{
    Runtime *runtime = actor->runtime;
    Config *config = actor->config;

    actor->mode_bits = (actor->mode_bits & 0xFFF0FFFF) | 0x20000;
    memset(runtime, 0, sizeof(Runtime));
    actor->flags |= 0x1000;
    actor->callbacks->release = func_1706F8;
    func_012DD0(&runtime->query, actor, 1, 0x10);
    register_query(&runtime->query);
    func_02D7E0(config, actor);
    actor->model->parts[actor->part].tint = 0.5f;
    if (config->registrar_owner) {
        runtime->slot_index = func_14AF78(config->registrar_owner, actor, config, func_16EFB8, func_170868, 0.7f, 1.2f);
        if (config->linked) {
            runtime->distance = D_001CECD0[D_001D04A0 - 16].distance;
            runtime->recovery_time = 1.5f;
            return 1;
        }
    }
    return 0;
}
