/* RAC5 role
 * Symbol: func_175B60
 * Name: UpdateSuckCannon
 * Kind: descriptive
 * Subsystem: Weapons / Suck Cannon
 * Confidence: high
 * Behavior: Update of the multiplayer Suck Cannon. Finds the muzzle point
 *   and the view direction of the holder and, in mode 1, asks func_0478D0 for
 *   a target within a range that depends on the weapon level. While there is a
 *   target it shows a reticle on it and turns the holder's aim vector towards
 *   it in the horizontal plane. Three timers count down to zero and the pose
 *   follows the firing state. While the fire button is held and the cooldown
 *   is over, it starts the trail and the sound in mode 0 or acts on the target
 *   in mode 1 when the weapon has ammunition; without the required status
 *   flags, or when the button is released, it stops the sound and the firing
 *   state.
 * Evidence: The class callback table names SuckCannon::update. func_021D08
 *   returns the gadget record of slot 12, whose words at 0x3C and 0x40 are
 *   read as level and ammunition count. func_104C00 is VEC_MulMat4Vec3,
 *   func_036F90 returns the button words of the holder, and func_073660 starts
 *   a sound with a handle that func_0737C8 stops. The meaning of the two
 *   status masks is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x175B60; one complete USA placement
 */

/* LEVEL_19.REL:0x175B60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int held;
    int pressed;
} Buttons;

typedef struct {
    char pad00[0x14];
    unsigned int flags;
} Status;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x84];
    Status status;
    char padD8[0x1C];
    int player;
    int bank;
    char padFC[0x1B8];
    Vec3 aim;
    char pad2C0[0x6A0];
    unsigned long flags960;
} Owner;

typedef struct {
    char pad00[0x28];
} Reticle;

typedef struct {
    Owner *owner;
    int pose;
    char pad08[4];
    Owner *target;
    float cooldown;
    float timer14;
    float timer18;
    int mode;
    Reticle reticle;
    char trail[0x2E8];
    char *voice;
    unsigned char forced;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Obj;

typedef struct {
    char pad00[0x3C];
    int level;
    int count;
} Info;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0x24];
    int kind;
} Rules;

typedef struct {
    char pad00[0xD];
    unsigned char level;
} Fade;

extern Vec3 D_001BF560;
extern int D_001D16A0;
extern char D_001D8530[];
extern char D_001D8558[];
extern float D_001D8580[];
extern Fade D_001DFDB0;
extern Sound *D_001BF578;
extern Rules *D_001A2C34;

extern float sqrtf(float x);
extern void func_104C00(Vec3 *out, Obj *matrix, Vec3 *in);
extern Info *func_021D08(unsigned int row, int column);
extern int func_05CAA0(Owner *owner);
extern char *func_0367E0(Owner *owner);
extern Owner *func_0478D0(Owner *owner, Vec4 *dir, char *view, Vec3 *from, int filter, char *table, float range);
extern void func_037058(Owner *owner);
extern void func_073440(Owner *target, Vec3 *out, int follow, int drift);
extern void func_0694A0(Reticle *reticle, int enabled, Owner *target, int value);
extern void func_069710(Reticle *reticle, Vec3 *pos, int player, int flags);
extern void func_05CAE8(Owner *owner);
extern void func_06FC38(Obj *obj, float time, unsigned int pose);
extern Buttons func_036F90(Owner *owner);
extern void func_0737C8(char *voice);
extern void func_189958(Obj *obj, char *trail);
extern void func_073660(Obj *obj, Sound *sound, char **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float volume, float pitch, float near, float far);
extern void func_176100(Obj *obj, Owner *target);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv;

        len = Sqrt(len);
        inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void Tick(float *timer)
{
    *timer -= 1.0f;
    if (*timer < 0.0f)
        *timer = 0.0f;
}

static inline void SetPose(Obj *obj, State *state, int pose)
{
    if (state->pose != pose) {
        state->pose = pose;
        func_06FC38(obj, 0.0f, pose);
    }
}

static inline void StopVoice(State *state)
{
    if (state->voice != 0)
        func_0737C8(state->voice);
}

static inline void PlaySound(Obj *obj, State *state, Sound *sound)
{
    if (sound != 0)
        func_073660(obj, sound, &state->voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

void func_175B60(Obj *obj)
{
    State *state = obj->state;
    Owner *owner = state->owner;
    Vec3 muzzle;
    Vec4 dir;
    Info *info;
    int filter;

    func_104C00(&muzzle, obj, &D_001BF560);
    info = func_021D08(12, owner->bank);
    filter = func_05CAA0(owner);
    dir = *(Vec4 *)(func_0367E0(owner) + 0x20);
    if (state->forced) {
        if (state->target != 0) {
            Sub((Vec3 *)&dir, &state->target->pos, &muzzle);
            Normalize((Vec3 *)&dir);
        }
    } else if (state->mode == 1) {
        if (D_001D16A0 == 0x13)
            state->target = func_0478D0(owner, &dir, func_0367E0(owner), &muzzle, filter, D_001D8558, D_001D8580[info->level]);
        else
            state->target = func_0478D0(owner, &dir, func_0367E0(owner), &muzzle, filter, D_001D8530, D_001D8580[info->level]);
    } else {
        state->target = 0;
    }
    if (state->target != 0) {
        Vec3 point;

        {
            Reticle *reticle = &state->reticle;

            func_037058(owner);
            func_073440(state->target, &point, 1, 0);
            func_0694A0(reticle, 1, state->target, 1);
            func_069710(reticle, &point, owner->player - 1, 0);
            func_05CAE8(owner);
            owner->flags960 |= 0x2000000000000UL;
            Sub(&owner->aim, &state->target->pos, &owner->pos);
            owner->aim.y = 0.0f;
            Normalize(&owner->aim);
        }
    }
    Tick(&state->cooldown);
    Tick(&state->timer18);
    Tick(&state->timer14);
    if (obj->mode != 1)
        SetPose(obj, state, 0);
    else
        SetPose(obj, state, 2);
    if ((func_036F90(owner).held & 0x20) && state->cooldown == 0.0f) {
        Status *status = &owner->status;

        if (D_001A2C34->kind == 2 ? (status->flags & 0x2200) : (status->flags & 0x2000)) {
            if (D_001D16A0 == 9) {
                if (D_001DFDB0.level > 0 && D_001DFDB0.level < 0x40)
                    D_001DFDB0.level = 0x80;
            }
            if (state->mode == 0) {
                if (obj->mode != 1) {
                    func_189958(obj, state->trail);
                    obj->mode = 1;
                    PlaySound(obj, state, D_001BF578);
                }
            } else if (state->mode == 1) {
                if (info->count != 0)
                    func_176100(obj, state->target);
            }
        } else {
            StopVoice(state);
            obj->mode = 0;
            if (info->count != 0)
                state->mode = 1;
        }
    } else {
        obj->mode = 0;
        StopVoice(state);
    }
}
