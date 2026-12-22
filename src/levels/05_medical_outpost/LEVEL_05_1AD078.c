/* RAC5 role
 * Symbol: func_1AD078
 * Name: SproutActivate
 * Kind: descriptive
 * Subsystem: Actors / Sprout
 * Confidence: high
 * Behavior: Activates a sprout: it remembers the start point, prepares
 *   twelve path segments, checks the ground and the path, and picks one of
 *   five variants from the key of its class entry. It limits the start point
 *   to the path, sets up and registers its bounds, and either restores the
 *   saved place of an earlier visit in mode 8 or starts its first mode. It
 *   returns 0 when a check fails, otherwise 1.
 * Evidence: The class table of the level names this function as the activate
 *   callback of the class Sprout. Three of the five keys are the class
 *   signatures of CannonSprout, ExplodeSprout and LadderSprout in the same
 *   table. The registration of the bounds is the same code as in other actor
 *   bodies.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AD078; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1AD078 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[8];
    unsigned int key_20;
    char pad_24[0x10];
} Model;

typedef struct {
    int pad_00;
    Model *models_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Actor Actor;

typedef struct {
    unsigned short slot_00;
    char pad_02;
    unsigned char active_pool_03;
    Actor *owner_04;
    Vec3 low_08;
    Vec3 high_14;
    unsigned char pool_20;
    char pad_21;
    unsigned short extra_flags_22;
} Bounds;

typedef struct {
    char segments_000[0x120];
    Bounds bounds_120;
    float limits_144[4];
    Vec3 origin_154;
    int spawned_160;
    Matrix *saved_164;
    int linked_168;
    int delay_16C;
    char pad_170;
    unsigned char active_171;
    unsigned char submode_172;
} Runtime;

typedef struct {
    char pad_00[0x34];
    int path_34;
    char pad_38[0x10];
    unsigned char stage_48;
} Config;

struct Actor {
    union {
        Matrix matrix;
        struct {
            char pad_00[0x30];
            Vec3 pos;
        } place;
    } u_00;
    Class *class_40;
    unsigned char model_44;
    unsigned char mode_45;
    char pad_46;
    unsigned char variant_47;
    char pad_48[0xC];
    Config *config_54;
    Runtime *runtime_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xF];
    unsigned char priority_77;
    unsigned int low_78 : 16;
    unsigned int layer_78 : 4;
    unsigned int high_78 : 12;
};

typedef struct {
    char pad_00[0x68];
} Pool;

extern unsigned char D_001E54EC;
extern Pool D_0021B3F8[];

extern int func_02E838(Config *config, Actor *actor, Runtime *runtime, unsigned char count);
extern int func_0147E8(Vec3 *pos, float *height, int flag, float range);
extern void func_02F4B0(float *limits, Config *config);
extern void func_02F5B8(Vec3 *pos, float *limits);
extern void func_0133E8(Bounds *bounds, Actor *actor, int mode, int value);
extern int func_018600(Matrix *a, Matrix *b, unsigned short *c, unsigned char *stage);
extern void func_1AE4D8(Actor *actor, unsigned char old_mode, unsigned char mode);
extern void func_1AE2F8(Actor *actor);
extern void func_092968(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);

static __inline__ void Copy(Vec3 *o, Vec3 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Register(Bounds *bounds)
{
    Actor *owner = bounds->owner_04;
    Model *model;
    Vec3 low;
    Vec3 high;
    unsigned int base;
    unsigned int plain;
    unsigned int flags;
    unsigned char pool;

    Add(&low, &bounds->low_08, &owner->u_00.place.pos);
    Add(&high, &bounds->high_14, &owner->u_00.place.pos);
    model = &owner->class_40->models_04[owner->model_44];
    base = owner->flags_64 & 0x1420;
    plain = base | 1;
    flags = base | 0x81;
    if (model->option_0C == 0) {
        flags = plain;
    }
    if (model->option_10) {
        flags |= 0x100;
    }
    if (model->option_14) {
        flags |= 0x200;
    }
    if (owner->class_40->kind_3F == 1) {
        flags |= 0x800;
    }
    if ((owner->flags_64 >> 3) & 1) {
        flags |= 0x400;
    }
    pool = bounds->pool_20;
    bounds->active_pool_03 = pool;
    func_092968(&D_0021B3F8[pool], &bounds->slot_00, &low, &high, flags | bounds->extra_flags_22);
}

int func_1AD078(Actor *actor)
{
    Runtime *runtime = actor->runtime_58;
    Config *config = actor->config_54;
    unsigned char stage;

    Copy(&runtime->origin_154, &actor->u_00.place.pos);
    if (!func_02E838(config, actor, runtime, 12)) {
        return 0;
    }
    actor->priority_77 = 40;
    actor->flags_64 |= 0x400;
    runtime->submode_172 = 0;
    runtime->linked_168 = 0;
    runtime->spawned_160 = 0;
    runtime->delay_16C = 30;
    if (!func_0147E8(&actor->u_00.place.pos, 0, 1, 2.0f)) {
        return 0;
    }
    if (config->path_34 == 0) {
        return 0;
    }
    runtime->active_171 = 0;
    switch (actor->class_40->models_04[actor->model_44].key_20) {
    case 0x9B63BF4D:
        actor->variant_47 = 0;
        break;
    case 0x5A45D019:
        actor->variant_47 = 1;
        break;
    case 0xD057AC67:
        actor->variant_47 = 2;
        break;
    case 0x71E93128:
        actor->variant_47 = 3;
        break;
    case 0x1585F42C:
        actor->variant_47 = 4;
        break;
    }
    func_02F4B0(runtime->limits_144, config);
    func_02F5B8(&actor->u_00.place.pos, runtime->limits_144);
    actor->flags_64 |= 0x1000;
    func_0133E8(&runtime->bounds_120, actor, 1, 16);
    actor->layer_78 = 2;
    stage = 0;
    func_018600(0, 0, 0, &stage);
    if (D_001E54EC || config->stage_48 == 0 || config->stage_48 < stage || runtime->saved_164 == 0) {
        runtime->saved_164 = 0;
        func_1AE4D8(actor, 0xFF, actor->mode_45);
    } else {
        actor->u_00.matrix = *runtime->saved_164;
        actor->mode_45 = 8;
        func_1AE2F8(actor);
    }
    Register(&runtime->bounds_120);
    return 1;
}
