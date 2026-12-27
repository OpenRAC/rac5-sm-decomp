/* RAC5 role
 * Symbol: func_11CA00
 * Name: Blaster_Update
 * Kind: inferred
 * Subsystem: Weapons / Blaster
 * Confidence: high
 * Behavior: Per-frame update of the blaster in one or two hands. It updates
 *   the second gun, takes the eye, direction and muzzle point of each hand,
 *   and looks for targets. While the lock button is held and the lock upgrade
 *   is owned, a found target is kept for its hand until its flags no longer
 *   mark it as a valid target; otherwise the nearest candidates are used and
 *   nothing is locked. It plays a rumble and a camera reaction while a locked
 *   target is seen, draws the reticles, aims both hands and turns the player
 *   toward the middle of the targets. Then it runs the fire timers, resets the
 *   pose when a shot is over, reads the fire button and fires the first or the
 *   second shot.
 * Evidence: Update callback of the class Blaster in the class table of the
 *   module. The exact multiplayer function LEVEL_16:0x12BDC8 is the same
 *   update. The state layout agrees with Blaster_Init and Blaster_GetShotPos
 *   in OpenRAC/rac-sac-decomp. The fire functions func_11D9B0 and func_11DAF0
 *   are accepted; the meaning of the upgrade test and of the timers is
 *   inferred from the calls.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x11DC70
 */

/* LEVEL_22.REL:0x11DC70 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad_00[0x1C];
    void (*update_1C)(Object *object, float step);
    char pad_20[0x1F];
    unsigned char kind_3F;
} Class;

typedef struct {
    char bytes[0x28];
} Reticle;

typedef struct {
    char bytes[0x24];
} Light;

typedef struct {
    char bytes[0x28];
} Glow;

typedef struct {
    char pad_00[0x14];
    unsigned int buttons_14;
} Pad;

typedef struct {
    int first;
    int second;
} Pair;

typedef struct {
    Matrix matrix;
    char pad_40[0x80];
    Pad pad_C0;
    char pad_D8[0x20];
    int slot_F8;
    char pad_FC[4];
    short state_100;
    short step_102;
    char pad_104[0x1B0];
    Vec4 heading_2B4;
    Vec3 aim_2C4;
    Vec3 aim_2D0;
    char pad_2DC[0x90];
    int animation_36C;
    char pad_370[0x22C];
    Object *body_59C;
    char pad_5A0[0x3C0];
    unsigned long abilities_960;
    char pad_968[0x5C];
    int vehicle_9C4;
    char pad_9C8[0x1C];
    float reach_9E4;
} Player;

typedef struct {
    Player *owner_00;
    float cooldown_04;
    int phase_08;
    Object *second_0C;
    Object *targets_10[2];
    Reticle reticles_18[2];
    Light light_68;
    Glow glow_8C;
    float time_B4;
    bool pressed_B8;
    bool repeat_B9;
    bool locked_BA[2];
    float delay_BC;
} State;

struct Object {
    Matrix matrix;
    Class *model;
    unsigned char index;
    unsigned char mode;
    char pad_46[0x12];
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char bytes[0x24];
} AimSettings;

typedef struct {
    char pad_00[0x24];
    int scheme_24;
} Options;

extern "C" {
extern Options *D_0015332C;
extern bool D_001539B0;
extern float D_00166504;
extern float D_00166508;
extern AimSettings D_00179720[];
extern Vec4 D_00179770;

extern float sqrtf(float x);
extern float func_001148(void);
extern void func_003468(int first, float x, float y, int second);
extern void func_003498(int first, float x, float y, int second);
extern void func_003798(const Vec4 *point, int flag, float a, float b);
extern int func_01EC08(Player *player);
extern int func_01F460(int item, int slot);
extern int func_01FAD0(int item, int feature, int slot);
extern int func_01FCD8(int item, int slot);
extern Matrix *func_031060(Player *player);
extern Pair func_031898(Player *player);
extern void func_0319C0(Player *player);
extern unsigned int func_041BC0(Player *player, int max, Object **targets, Vec4 *direction, const Matrix *view, const Vec4 *eye, float range, int strict, const AimSettings *settings);
extern int func_060788(Player *player);
extern void func_0607B0(Player *player);
extern void func_06B128(Reticle *reticle, int enabled, Object *target, int value);
extern void func_06B380(Reticle *reticle, const Vec4 *point, int index, int mode);
extern float func_06F590(Object *object);
extern int func_06F5B8(Object *object, int track);
extern void func_06F718(Object *object, unsigned int index, float blend, int start, int loop, float rate);
extern void func_073158(Object *object, Vec4 *out, int follow, int drift);
extern void func_073188(Object *object, Vec4 *out, int follow, int drift);
extern void func_0FE2B8(Vec4 *out, const void *matrix, const Vec4 *point);
extern void func_102DF8(float offset, Object *object, Glow *glow);
extern void func_103338(Light *light);
extern void func_1033A8(Object *object, Light *light, unsigned int index);
extern int func_11D9B0(Object *object, Vec4 *points, Vec4 *directions, char hand, unsigned int count);
extern void func_11DAF0(Object *object, Vec4 *out, int *count, signed char hand);

void func_11CA00(Object *object, float step);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

template <class T> static inline void Scale(T *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

template <class T> static inline void Unit(T *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        return;
    Scale(v, 1.0f / Sqrt(square));
}

template <class T, class U> static inline void Copy(T *out, const U *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void CopyAll(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

template <class T> static inline void Subtract(T *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline float SquareDistance(const Vec4 *a, const Vec4 *b)
{
    return (a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z);
}

static inline void Flatten(Vec3 *v, const Vec4 *normal)
{
    Vec4 along;
    float dot = v->x * normal->x + v->y * normal->y + v->z * normal->z;

    along.x = dot * normal->x;
    along.y = dot * normal->y;
    along.z = dot * normal->z;
    v->x -= along.x;
    v->y -= along.y;
    v->z -= along.z;
}

static inline const Pad *GetPad(const Player *player)
{
    return &player->pad_C0;
}

static inline bool IsAlternate(void)
{
    return D_0015332C->scheme_24 == 2;
}

static inline unsigned int Held(const Pad *pad, unsigned int mask)
{
    return pad->buttons_14 & mask;
}

static inline int Any(const Pad *pad, unsigned int alternate, unsigned int normal)
{
    return (IsAlternate() ? Held(pad, alternate) : Held(pad, normal)) != 0;
}

#define FIRE_PRESSED(player) (D_0015332C->scheme_24 == 2 ? GetPad(player)->buttons_14 & 0x2200 : GetPad(player)->buttons_14 & 0x2000)

static inline bool ReticlesShown(void)
{
    return !D_001539B0;
}

static inline void ResetMode(Object *object)
{
    if (object != 0 && object->mode >= 4 && object->mode < 0xFE)
        object->mode = 0;
}

void func_11CA00(Object *object, float step)
{
    Vec4 eyes[2];
    Vec4 directions[2];
    Vec4 muzzles[2];
    State *state = object->state;
    Player *player = state->owner_00;
    int strict;
    unsigned int hands;
    int level;
    unsigned int found;
    int any;
    int held;
    float reach;
    signed char hand;

    if (state->second_0C != 0)
        state->second_0C->model->update_1C(state->second_0C, step);
    hands = 1;
    func_01F460(2, player->slot_F8);
    strict = func_060788(player);
    if (state->second_0C != 0)
        hands = 2;
    level = func_01FCD8(2, player->slot_F8);
    for (unsigned int i = 0; i < hands; i++) {
        Object *gun;

        func_0FE2B8(&eyes[i], object, &D_00179770);
        CopyAll(&directions[i], &func_031060(player)->forward);
        gun = object;
        if (i == 1)
            gun = state->second_0C;
        func_0FE2B8(&muzzles[i], gun, &D_00179770);
    }
    Object *targets[2] = {0, 0};
    found = 0;
    reach = D_00166504 * player->reach_9E4;
    held = Any(&player->pad_C0, 0x40000, 0xC00);
    any = 0;
    if (func_01FAD0(2, 2, player->slot_F8) && held && player->state_100 != 0x1F) {
        Object *candidates[12] = {0};
        int locked = 1;
        unsigned int count = func_041BC0(player, 12, candidates, directions, func_031060(player), eyes, reach - D_00166508, strict, &D_00179720[level]);

        for (unsigned int i = 0; i < hands; i++) {
            if (state->locked_BA[i]) {
                int kept = 0;
                int j;

                for (j = count - 1; j >= 0; j--) {
                    if (candidates[j] == state->targets_10[i] && candidates[j]->model->kind_3F == 1) {
                        state->targets_10[i] = candidates[j];
                        any = 1;
                        kept = 1;
                        found++;
                        targets[i] = candidates[j];
                    }
                }
                if (!kept) {
                    targets[i] = 0;
                    if ((state->targets_10[i]->flags & 0x40F) != 1) {
                        state->targets_10[i] = 0;
                        state->locked_BA[i] = 0;
                    }
                }
            } else if (i < count) {
                targets[i] = candidates[i];
                state->targets_10[i] = candidates[i];
                state->locked_BA[i] = locked;
            }
        }
    } else {
        Object *candidates[2];
        unsigned int count = func_041BC0(player, hands, candidates, directions, func_031060(player), eyes, reach - D_00166508, strict, &D_00179720[level]);

        for (unsigned int i = 0; i < hands; i++) {
            if (i < count) {
                found++;
                targets[i] = candidates[i];
            } else {
                targets[i] = 0;
            }
            state->targets_10[i] = 0;
            state->locked_BA[i] = 0;
        }
    }
    if (any && (targets[0] || targets[1])) {
        func_0319C0(player);
        func_003468(100, 5.0f, 1.0f, 2);
        func_003498(100, 1.14f, 1.0f, 2);
        if (targets[0])
            func_003798(&targets[0]->matrix.position, 0, 1.0f, -func_001148());
        else
            func_003798(&targets[1]->matrix.position, 0, 1.0f, -func_001148());
    }
    Vec3 aims[2];
    if (found != 0) {
        if (found == 2) {
            Vec4 side;

            AddScaled(&side, &player->body_59C->matrix.position, &func_031060(player)->right, 20.0f);
            if (SquareDistance(&targets[0]->matrix.position, &side) < SquareDistance(&targets[1]->matrix.position, &side)) {
                Object *other = targets[1];

                targets[1] = targets[0];
                targets[0] = other;
            }
        } else if (targets[1] && !targets[0]) {
            targets[0] = targets[1];
        }
        for (unsigned int i = 0; i < found; i++) {
            if (targets[i] && ReticlesShown()) {
                Vec4 point;

                func_0319C0(player);
                func_073188(targets[i], &point, 1, 0);
                func_06B128(&state->reticles_18[i], 1, targets[i], 1);
                func_06B380(&state->reticles_18[i], &point, 0, 0);
            }
        }
        func_0607B0(player);
        for (unsigned int i = 0; i < found; i++) {
            Vec4 point;

            func_073158(targets[i], &point, 0, 0);
            Subtract(&directions[i], &point, &muzzles[i]);
            Unit(&directions[i]);
            Subtract(&aims[i], &targets[i]->matrix.position, &player->matrix.position);
            Unit(&aims[i]);
            Flatten(&aims[i], &player->matrix.up);
            Unit(&aims[i]);
        }
        Vec4 center;
        if (hands == 2 && found == 2) {
            center.x = (targets[0]->matrix.position.x + targets[1]->matrix.position.x) * 0.5f;
            center.y = (targets[0]->matrix.position.y + targets[1]->matrix.position.y) * 0.5f;
            center.z = (targets[0]->matrix.position.z + targets[1]->matrix.position.z) * 0.5f;
            center.w = 1.0f;
        } else if (hands == 2) {
            CopyAll(&directions[1], &directions[0]);
            Copy(&aims[1], &aims[0]);
            CopyAll(&center, &targets[0]->matrix.position);
        } else {
            CopyAll(&center, &targets[0]->matrix.position);
        }
        player->abilities_960 |= 0x2000000000000UL;
        Subtract(&player->heading_2B4, &center, &player->matrix.position);
        player->heading_2B4.y = 0.0f;
        Unit(&player->heading_2B4);
    }
    if (hands == 2) {
        Copy(&player->aim_2C4, &aims[0]);
        Copy(&player->aim_2D0, &aims[1]);
    } else {
        Copy(&player->aim_2C4, &aims[0]);
        Copy(&player->aim_2D0, &func_031060(player)->forward);
    }
    state->cooldown_04 -= step;
    if (state->cooldown_04 < 0.0f)
        state->cooldown_04 = 0.0f;
    if (state->time_B4 != 0.0f) {
        state->time_B4 += step;
        if (state->time_B4 < 0.3f && state->time_B4 > 0.16666667f && func_01EC08(player) && hands == 2 && state->pressed_B8 && FIRE_PRESSED(player))
            state->repeat_B9 = 1;
    }
    if (state->owner_00->vehicle_9C4 != 12) {
        func_102DF8(func_01FAD0(2, 1, object->state->owner_00->slot_F8) ? 0.15f : 0.0f, object, &state->glow_8C);
        for (unsigned int i = 0; i < 1; i++)
            func_1033A8(object, &state->light_68, i);
    }
    if (state->phase_08 == 3 && (func_06F5B8(object, 0) || (state->time_B4 > 0.3f && !state->repeat_B9))) {
        object->mode = 0;
        state->phase_08 = 0;
        func_06F718(object, 0, 0.1f, 0, 1, 0.0f);
        ResetMode(object);
        if (player->state_100 == 0x45) {
            player->step_102 = 0;
            player->animation_36C = 0x5B;
            func_06F718(player->body_59C, 0x5B, 0.2f, 0, 1, 0.0f);
        }
        state->time_B4 = 0.0f;
        state->repeat_B9 = 0;
    }
    Pair input = func_031898(player);
    hand = -1;
    func_06F590(player->body_59C);
    if (state->cooldown_04 == 0.0f && func_01EC08(player) && (input.first & 0x20) && (object->mode == 0 || object->mode == 4)) {
        if (FIRE_PRESSED(player)) {
            state->pressed_B8 = 1;
            hand = 0;
            if (hands == 2) {
                object->mode = 6;
            } else {
                if (player->state_100 == 5)
                    state->delay_BC = (5.000099658966064f / STEP);
                object->mode = 4;
            }
        }
    } else if (state->time_B4 > 0.43333334f && state->repeat_B9) {
        state->pressed_B8 = 0;
        hand = 1;
    }
    if (state->delay_BC != 0.0f) {
        state->delay_BC -= 1.0f;
        if (state->delay_BC <= 0.0f) {
            state->delay_BC = 0.0f;
            hand = 0;
        } else {
            hand = -1;
        }
    }
    if (hand != -1) {
        int count = 0;

        func_11DAF0(object, eyes, &count, hand);
        func_11D9B0(object, eyes, directions, hand, count);
    }
    func_103338(&state->light_68);
}
