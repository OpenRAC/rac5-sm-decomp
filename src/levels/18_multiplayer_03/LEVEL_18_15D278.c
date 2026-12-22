/* RAC5 role
 * Symbol: func_15D278
 * Name: MegaCannonGun::update
 * Kind: descriptive
 * Subsystem: Weapon / Mega Cannon
 * Confidence: high
 * Behavior: Runs once per frame for the mega cannon. While the game mode
 *   that lets guns aim on their own is active and the owner is ready, it finds
 *   the first living actor of the other team, turns the gun and its owner
 *   toward a point above it with a damped spring, and marks the gun as aimed
 *   once the direction agrees; an aimed gun is prepared and fired. Otherwise
 *   the gun is started once and then follows its owner each frame, and a
 *   pending global request fires the gun of team zero.
 * Evidence: The function is the update callback registered for the class
 *   MegaCannonGun. func_15E0D8 and func_15DD60 are called together with the
 *   stored target (position at 0x10, actor at 0x28, valid flag at 0x2C) and
 *   create the shot; D_001D65F8 holds stiffness, damping and limit of the turn
 *   spring, stepped at most twice at 60 Hz. The meaning of the values returned
 *   by func_111BB8 and func_111BF0 and who sets the request byte D_001BF268
 *   are unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15D278; one complete USA placement
 */

/* LEVEL_18.REL:0x15D278 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringParams;

typedef struct {
    char pad00[0x18];
    unsigned char team;
} ActorConfig;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x54 - 0x40];
    ActorConfig *config;
    char pad58[0x64 - 0x58];
    unsigned int flags;
    char pad68[0x80 - 0x68];
} Actor;

typedef struct {
    char pad00[0xC];
    Actor *actors;
    char pad10[0x30 - 0x10];
    int count;
} Group;

typedef struct {
    Vec4 forward;
    Vec4 up;
    Vec4 right;
    Vec4 position;
    Group *group;
} Owner;

typedef struct {
    Owner *owner;
    unsigned char team;
} GunConfig;

typedef struct {
    Vec3 position;
    char pad0C[0x18 - 0x0C];
    Actor *actor;
} Target;

typedef struct {
    void *client;
    Vec3 spin;
    Target target;
    unsigned char hasTarget;
    unsigned char aimed;
} GunState;

typedef struct {
    Vec4 forward;
    Vec4 up;
    Vec4 right;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    char pad46[0x54 - 0x46];
    GunConfig *config;
    GunState *data;
} Gun;

typedef struct {
    float delta;
} Clock;

extern Clock D_0019C1A4;
extern unsigned char D_001BF268;
extern SpringParams D_001D65F8;

extern float sqrtf(float x);
extern int func_111BB8(void);
extern unsigned int func_111BF0(void);
extern int func_159C48(Owner *owner);
extern void func_159C58(Owner *owner, GunState *data);
extern void func_159C68(Owner *owner, Vec4 *position, Vec4 *right);
extern void func_159D78(Owner *owner);
extern int func_159F48(Owner *owner);
extern void func_15D888(Gun *gun);
extern void func_15DA40(Gun *gun, float dt);
extern void func_15DB50(void);
extern void func_15DD60(Gun *gun, const Target *target, void *client);
extern void func_15E0D8(Gun *gun);

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void PlanarOffset(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static __inline__ void NormalizePlanar(Vec4 *v)
{
    float one = 1.0f;
    float square = v->x * v->x + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        square = one / sqrtf(square);
        v->x = square * v->x;
        v->z = square * v->z;
    }
}

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float *speed, float target, const SpringParams *params)
{
    float stiffness = params->stiffness;
    float damping = params->damping;
    float limit = params->limit;
    int most = 2;
    int wanted = (int)(D_0019C1A4.delta * 59.998802f);
    int steps = *Min(&wanted, &most);
    int i;

    for (i = 0; i < steps; i++) {
        *speed = (target - *value) * stiffness - *speed * damping;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

void func_15D278(Gun *gun, float dt)
{
    GunConfig *config;
    GunState *data;

    if (func_111BB8() == 1)
        return;
    config = gun->config;
    data = gun->data;
    if (func_111BF0() && config->team == 1) {
        if (func_159F48(config->owner)) {
            if (data->aimed) {
                func_15E0D8(gun);
                func_15DD60(gun, data->hasTarget ? &data->target : 0, 0);
            } else {
                Actor *actor = config->owner->group->actors;
                Actor *end = actor + config->owner->group->count;

                for (; actor != end; actor++) {
                    if ((actor->flags & 1) && actor->config->team != config->team) {
                        Target aim;
                        Vec4 offset;
                        float facing;

                        Copy(&aim.position, (Vec3 *)&actor->position);
                        aim.position.y += 5.0f;
                        PlanarOffset(&offset, &aim.position, (Vec3 *)&gun->position);
                        NormalizePlanar(&offset);
                        Spring(&gun->forward.x, &data->spin.x, offset.x, &D_001D65F8);
                        gun->forward.y = 0.0f;
                        Spring(&gun->forward.z, &data->spin.z, offset.z, &D_001D65F8);
                        NormalizePlanar(&gun->forward);
                        gun->right.x = -gun->forward.z;
                        gun->right.y = 0.0f;
                        gun->right.z = gun->forward.x;
                        Copy((Vec3 *)&config->owner->forward, (Vec3 *)&gun->forward);
                        config->owner->right.x = -config->owner->forward.z;
                        config->owner->right.y = 0.0f;
                        config->owner->right.z = config->owner->forward.x;
                        facing = offset.x * gun->forward.x + offset.z * gun->forward.z;
                        func_159C68(config->owner, &gun->position, &gun->right);
                        if (facing > 0.999f)
                            data->aimed = 1;
                        break;
                    }
                }
            }
        }
    } else if (gun->state == 0) {
        func_15D888(gun);
        gun->state = 1;
    } else if (gun->state == 1) {
        if (func_159C48(config->owner)) {
            func_159C58(config->owner, data);
            func_15D888(gun);
            func_15DA40(gun, dt);
            ((void (*)(Gun *gun))func_15DB50)(gun);
            if (data->target.actor == 0 || !(data->target.actor->flags & 1))
                func_159D78(config->owner);
        }
    }
    if (D_001BF268 && config->team == 0) {
        func_15E0D8(gun);
        func_15DD60(gun, data->hasTarget ? &data->target : 0, data->client);
        D_001BF268 = 0;
    }
}
