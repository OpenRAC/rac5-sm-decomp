/* RAC5 role
 * Symbol: func_12B818
 * Name: Blaster_Update
 * Kind: inferred
 * Subsystem: weapons
 * Confidence: high
 * Behavior: Per-frame update of a multiplayer player's blaster: takes the
 *   muzzle positions of one or two guns, finds and keeps locked targets while
 *   the aim button is held, draws their reticles, turns the player and both
 *   arms toward them, then runs the cooldown, animation and glow and fires
 *   when the button is pressed.
 * Evidence: The state holds two targets, two lock flags, two reticles and a
 *   partner gun; func_047478 fills the candidate list, func_069CE0 places a
 *   reticle on each target, and func_12CA48 and func_12C908 receive the
 *   muzzles, directions and shot count when a shot is due.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x12CA98
 */

/* LEVEL_17.REL:0x12CA98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    float x;
    float y;
    float z;
    float w;
} Row;

typedef struct {
    Row right;
    Row up;
    Row front;
    Row pos;
} Matrix;

typedef struct Object Object;
typedef struct Player Player;

typedef struct {
    char pad_00[0x1C];
    void (*update)(Object *object, float dt);
    char pad_20[0x1F];
    unsigned char team_kind;
} Info;

typedef struct {
    int visible_bits;
    char pad_04[0x24];
} Reticle;

typedef struct {
    char data[0x24];
} Effect;

typedef struct {
    char data[0x28];
} Glow;

typedef struct {
    Player *player;
    float cooldown;
    int mode;
    Object *partner;
    Object *targets[2];
    Reticle reticles[2];
    Effect effect;
    Glow glow;
    float timer;
    bool armed;
    bool pressed;
    bool locked[2];
    float delay;
} State;

struct Object {
    Matrix matrix;
    Info *info;
    char pad_44;
    unsigned char anim;
    char pad_46[0x12];
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x14];
    unsigned int buttons;
} Pad;

struct Player {
    Matrix matrix;
    char pad_40[0x80];
    Pad pad;
    char pad_D8[0x1C];
    int index;
    int selector;
    char pad_FC[4];
    short action;
    short action_time;
    char pad_104[0x1B0];
    Vec3 aim;
    char pad_2C0[4];
    Vec3 arm_left;
    Vec3 arm_right;
    char pad_2DC[0x90];
    int anim;
    char pad_370[0x22C];
    Object *body;
    char pad_5A0[0x3C0];
    unsigned long flags;
    char pad_968[0x5C];
    int weapon;
    char pad_9C8[0x1C];
    float range_scale;
};

typedef struct {
    char data[0x24];
} Settings;

typedef struct {
    char pad_00[0x24];
    int mode;
} Controls;

typedef struct {
    int low;
    int high;
} Pair;

extern "C" {
extern Controls *D_001950B4;
extern float D_001B0B54;
extern float D_001B0B58;
extern Settings D_001C4630[2];
extern Vec4 D_001C4680;

extern void *memset(void *out, int value, unsigned int size);
extern float sqrtf(float x);
extern float func_000FD0(void);
extern void func_0032E0(int first, float x, float y, int second);
extern void func_003310(int first, float x, float y, int second);
extern void func_003610(Row *position, int flag, float a, float b);
extern int func_020FC0(Player *player);
extern void *func_021A48(unsigned int row, int column);
extern int func_021FE0(int a0, int a1, int a2);
extern int func_0221E8(int mode, int field);
extern Matrix *func_036DA0(Player *player);
extern Pair func_037550(Player *player);
extern void func_037618(Player *player);
extern int func_047478(Player *player, int limit, Object **targets, Vec4 *direction, Matrix *matrix, Vec4 *origin, int narrow, const Settings *settings, float range);
extern int func_05D070(Player *player);
extern void func_05D0B8(Player *player);
extern void func_069A70(Reticle *reticle, int enabled, Object *object, int value);
extern void func_069CE0(Reticle *reticle, Vec4 *position, int index, int a3);
extern float func_070160(Object *object);
extern int func_070188(Object *object, int flag);
extern void func_0703D8(Object *object, unsigned int index, float x, int a, int b, float y);
extern void func_0739F8(Object *object, Vec4 *out, int follow, int drift);
extern void func_073A28(Object *object, Vec4 *out, int follow, int drift);
extern void func_103D88(Vec4 *out, Object *object, Vec4 *in);
extern void func_1085C0(float offset, Object *object, Glow *glow);
extern void func_108B00(Effect *effect);
extern void func_108B70(Object *object, Effect *effect, unsigned int view);
extern int func_12C908(Object *object, Vec4 *origins, Vec4 *directions, char kind, unsigned int count);
extern void func_12CA48(Object *object, Vec4 *out, int *count, signed char mode);

void func_12B818(Object *self, float dt);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float k = 1.0f / Sqrt(squared);

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ bool IsAlternate(void)
{
    return D_001950B4->mode == 2;
}

static __inline__ unsigned int Held(const Pad *pad, unsigned int mask)
{
    return pad->buttons & mask;
}

static __inline__ int Any(const Pad *pad, unsigned int alternate, unsigned int normal)
{
    return (IsAlternate() ? Held(pad, alternate) : Held(pad, normal)) != 0;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *v)
{
    out->x -= v->x;
    out->y -= v->y;
    out->z -= v->z;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    return (a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z);
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float GlowOffset(Object *object)
{
    if (func_021FE0(2, 1, object->state->player->selector))
        return 0.15f;
    return 0.0f;
}

static __inline__ void StopAnim(Object *object)
{
    if (object && object->anim >= 4 && object->anim < 0xFE)
        object->anim = 0;
}

void func_12B818(Object *self, float dt)
{
    State *state = self->state;
    Player *player = state->player;
    Vec4 muzzles[2];
    Vec4 directions[2];
    Vec4 origins[2];
    Object *hits[2];
    int narrow;
    unsigned int count;
    int level;
    unsigned int found;
    int changed;
    float range;
    int aiming;
    signed char kind;

    if (state->partner)
        state->partner->info->update(state->partner, dt);
    count = 1;
    func_021A48(2, player->selector);
    narrow = func_05D070(player);
    if (state->partner)
        count = 2;
    level = func_0221E8(2, player->selector);
    for (unsigned int i = 0; i < count; i++) {
        Object *gun;

        func_103D88(&muzzles[i], self, &D_001C4680);
        Copy4(&directions[i], (Vec4 *)&func_036DA0(player)->front);
        gun = self;
        if (i == 1)
            gun = state->partner;
        func_103D88(&origins[i], gun, &D_001C4680);
    }
    memset(hits, 0, sizeof(hits));
    found = 0;
    range = D_001B0B54 * player->range_scale;
    aiming = Any(&player->pad, 0x40000, 0xC00);
    changed = 0;
    if (func_021FE0(2, 2, player->selector) && aiming && player->action != 0x1F) {
        Object *candidates[12];
        int total;
        int locked = 1;
        int j;

        memset(candidates, 0, sizeof(candidates));
        total = func_047478(player, 12, candidates, directions, func_036DA0(player), muzzles, narrow, &D_001C4630[level], range - D_001B0B58);
        for (unsigned int i = 0; i < count; i++) {
            int seen = 0;

            if (state->locked[i]) {
                for (j = total - 1; j >= 0; j--) {
                    if (candidates[j] == state->targets[i] && candidates[j]->info->team_kind == 1) {
                        state->targets[i] = candidates[j];
                        changed = 1;
                        seen = 1;
                        found++;
                        hits[i] = candidates[j];
                    }
                }
                if (!seen) {
                    hits[i] = 0;
                    if ((state->targets[i]->flags & 0x40F) != 1) {
                        state->targets[i] = 0;
                        state->locked[i] = 0;
                    }
                }
            } else if (i < total) {
                hits[i] = candidates[i];
                state->targets[i] = candidates[i];
                state->locked[i] = locked;
            }
        }
    } else {
        Object *candidates[12];
        unsigned int total;

        total = func_047478(player, count, candidates, directions, func_036DA0(player), muzzles, narrow, &D_001C4630[level], range - D_001B0B58);
        for (unsigned int i = 0; i < count; i++) {
            if (i < total) {
                found++;
                hits[i] = candidates[i];
            } else {
                hits[i] = 0;
            }
            state->targets[i] = 0;
            state->locked[i] = 0;
        }
    }
    if (changed && (hits[0] || hits[1])) {
        func_037618(player);
        func_0032E0(0x64, 5.0f, 1.0f, 2);
        func_003310(0x64, 1.1399999856948853f, 1.0f, 2);
        if (hits[0])
            func_003610(&hits[0]->matrix.pos, 0, 1.0f, -func_000FD0());
        else
            func_003610(&hits[1]->matrix.pos, 0, 1.0f, -func_000FD0());
    }
    Vec3 arms[2];

    if (found) {
        Vec4 point;
        Vec3 along;
        Vec4 center;

        if (found == 2) {
            Matrix *matrix = func_036DA0(player);

            AddScaled((Vec3 *)&point, (Vec3 *)&player->body->matrix.pos, (Vec3 *)&matrix->right, 20.0f);
            if (DistanceSquared((Vec3 *)&hits[0]->matrix.pos, (Vec3 *)&point) < DistanceSquared((Vec3 *)&hits[1]->matrix.pos, (Vec3 *)&point)) {
                Object *swap = hits[1];

                hits[1] = hits[0];
                hits[0] = swap;
            }
        } else if (hits[1] && !hits[0]) {
            hits[0] = hits[1];
        }
        for (unsigned int i = 0; i < found; i++) {
            if (hits[i]) {
                func_037618(player);
                func_073A28(hits[i], &point, 1, 0);
                func_069A70(&state->reticles[i], 1, hits[i], 1);
                func_069CE0(&state->reticles[i], &point, player->index - 1, 0);
            }
        }
        func_05D0B8(player);
        for (unsigned int i = 0; i < found; i++) {
            func_0739F8(hits[i], &point, 0, 0);
            Sub((Vec3 *)&directions[i], (Vec3 *)&point, (Vec3 *)&origins[i]);
            Normalize((Vec3 *)&directions[i]);
            Sub(&arms[i], (Vec3 *)&hits[i]->matrix.pos, (Vec3 *)&player->matrix.pos);
            Normalize(&arms[i]);
            Scale(&along, (Vec3 *)&player->matrix.up, Dot(&arms[i], (Vec3 *)&player->matrix.up));
            Subtract(&arms[i], &along);
            Normalize(&arms[i]);
        }
        if (count == 2 && found == 2) {
            point.x = (hits[0]->matrix.pos.x + hits[1]->matrix.pos.x) * 0.5f;
            point.y = (hits[0]->matrix.pos.y + hits[1]->matrix.pos.y) * 0.5f;
            point.z = (hits[0]->matrix.pos.z + hits[1]->matrix.pos.z) * 0.5f;
            point.w = 1.0f;
        } else {
            if (count == 2) {
                func_0739F8(hits[0], &center, 0, 0);
                Sub((Vec3 *)&directions[1], (Vec3 *)&center, (Vec3 *)&origins[1]);
                Normalize((Vec3 *)&directions[1]);
                Sub(&arms[1], (Vec3 *)&hits[0]->matrix.pos, (Vec3 *)&player->matrix.pos);
                Normalize(&arms[1]);
            }
            Copy4(&point, (Vec4 *)&hits[0]->matrix.pos);
        }
        player->flags |= 1L << 49;
        Sub(&player->aim, (Vec3 *)&point, (Vec3 *)&player->matrix.pos);
        player->aim.y = 0.0f;
        Normalize(&player->aim);
    }
    if (count == 2) {
        Copy3(&player->arm_left, &arms[0]);
        Copy3(&player->arm_right, &arms[1]);
    } else {
        Copy3(&player->arm_left, &arms[0]);
        Copy3(&player->arm_right, (Vec3 *)&func_036DA0(player)->front);
    }
    state->cooldown -= dt;
    if (state->cooldown < 0.0f)
        state->cooldown = 0.0f;
    if (state->timer != 0.0f) {
        state->timer += dt;
        if (state->timer < 0.19166666269302368f && 0.10000000149011612f < state->timer) {
            if (func_020FC0(player) && count == 2 && state->armed) {
                if (D_001950B4->mode == 2 ? Held(&player->pad, 0x2200) : Held(&player->pad, 0x2000))
                    state->pressed = 1;
            }
        }
    }
    if (state->player->weapon != 12) {
        func_1085C0(GlowOffset(self), self, &state->glow);
        for (unsigned int i = 0; i < 2; i++)
            func_108B70(self, &state->effect, i);
    }
    if (state->mode == 3) {
        if (func_070188(self, 0) || (0.19166666269302368f < state->timer && !state->pressed)) {
            self->anim = 0;
            state->mode = 0;
            func_0703D8(self, 0, 0.10000000149011612f, 0, 1, 0.0f);
            StopAnim(self);
            if (player->action == 0x45) {
                player->action_time = 0;
                player->anim = 0x5B;
                func_0703D8(player->body, 0x5B, 0.20000000298023224f, 0, 1, 0.0f);
            }
            state->timer = 0.0f;
            state->pressed = 0;
        }
    }
    Pair buttons = func_037550(player);

    func_070160(player->body);
    kind = -1;
    if (state->cooldown == 0.0f && func_020FC0(player) && (buttons.low & 0x20) && (self->anim == 0 || self->anim == 4)) {
        if (D_001950B4->mode == 2 ? Held(&player->pad, 0x2200) : Held(&player->pad, 0x2000)) {
            state->armed = 1;
            kind = 0;
            if (count == 2) {
                self->anim = 6;
            } else {
                if (player->action == 5)
                    state->delay = (5.0000996589660645f / STEP);
                self->anim = 4;
            }
        }
    } else if (0.23333333432674408f < state->timer && state->pressed) {
        state->armed = 0;
        kind = 1;
    }
    if (state->delay != 0.0f) {
        state->delay -= 1.0f;
        if (state->delay <= 0.0f) {
            state->delay = 0.0f;
            kind = 0;
        } else {
            kind = -1;
        }
    }
    if (kind != -1) {
        int shots = 0;

        func_12CA48(self, muzzles, &shots, kind);
        func_12C908(self, muzzles, directions, kind, shots);
    }
    func_108B00(&state->effect);
}
