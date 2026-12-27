/* RAC5 role
 * Symbol: func_179450
 * Name: ShockSoldierMP::update
 * Kind: recovered
 * Subsystem: Moby / Enemy
 * Confidence: high
 * Behavior: Runs one frame of the state machine of a multiplayer shock
 *   soldier. It registers with the group of its spawner, waits or follows its
 *   path, turns toward its target and strikes it, returns home when the target
 *   is lost, and plays the hit and death states. After the state code it
 *   updates its particles, clears or sets the group flag of its slot by a
 *   volume test and follows the ground height.
 * Evidence: The class name comes from the callback table. func_17A3F0
 *   changes the state, func_1496F0 and func_1493E8 claim and query a group
 *   slot, func_013160 turns toward the target and the target's own callback
 *   receives the hit with an amount from D_001D0250. The meaning of the state
 *   numbers is inferred.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x17A800
 */

/* LEVEL_18.REL:0x17A800 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Animation {
    char pad_00[8];
    float speed;
};

struct Moby;

struct ClassCallbacks {
    char pad_00[0x28];
    void (*reached)(struct Moby *moby);
};

struct Class {
    char pad_00[0x10];
    struct ClassCallbacks *callbacks;
    char pad_14[0x0C];
    int (*hit)(struct Moby *moby, int kind, int damage, struct Vec3 *from, struct Vec3 *direction, struct Moby *source, float force);
    unsigned int tag;
};

struct Member {
    struct Moby *moby;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[3];
};

struct Group {
    struct Member members[12];
};

struct Owner {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    struct Group *group;
};

struct Volume;

struct Vars {
    float x;
    float z;
    float heading[2];
    struct Volume *shade;
    char pad_14[0x18];
    struct Owner *owner;
    int visible;
    unsigned char ranged;
    char pad_35;
    unsigned char shaded;
    unsigned char grounded;
};

struct Blend {
    float from;
    float to;
    float t;
};

struct Data {
    unsigned short handle;
    char pad_02;
    unsigned char pool;
    char pad_04[0x20];
    float home_x;
    float home_z;
    char pad_2C[4];
    char body[0x1C];
    struct Vec3 origin;
    char *particles[4];
    struct Vec3 directions[4];
    float clock;
    struct Blend ground;
    struct Moby *target;
    unsigned char index;
    unsigned char start_state;
    unsigned char last_state;
    unsigned char armed;
    unsigned char updated;
    char pad_B1;
    unsigned char fired;
};

struct Moby {
    char pad_00[0x20];
    struct Vec3 direction;
    char pad_2C[4];
    struct Vec3 position;
    char pad_3C[4];
    struct Class *type;
    char pad_44;
    unsigned char state;
    unsigned char phase;
    char pad_47;
    struct Animation *animation;
    char pad_4C[8];
    struct Vars *vars;
    struct Data *data;
    char pad_5C[8];
    int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
};

struct Amounts {
    float first[4];
    float second[4];
};

struct Pool {
    char pad_00[0x68];
};

struct Shape;
struct Trail;

extern int D_001D1A20;
extern struct Amounts D_001D0250[];
extern float D_001D8A08[];
extern float D_001D8A38[];
extern float D_001D8A44[];
extern struct Pool D_001DE778[];
extern struct Shape D_001D9920;
extern struct Trail D_001C5610;

extern int rand(void);
extern float fabsf(float x);
extern float func_013160(struct Moby *moby, float *x, float *z, float *goal, float *steer);
extern int func_013D50(struct Moby *moby, struct Moby *target, float height, float limit, float threshold);
extern int func_02D2C8(float amount, struct Vars *vars, struct Moby *moby, float *move, unsigned int flags);
extern void func_063998(struct Moby *moby, struct Shape *shape, struct Trail *trail);
extern float func_06F1F0(struct Moby *moby);
extern int func_06F218(struct Moby *moby, int next);
extern void func_06F370(struct Moby *moby, unsigned int animation, float blend, int first, int second, float start);
extern int func_075B30(const struct Volume *volume, const float *point);
extern void func_085D88(struct Pool *pool, unsigned int handle);
extern int func_1493E8(struct Owner *owner, int index);
extern void func_1494E8(struct Owner *owner, int index);
extern int func_1496F0(struct Owner *owner, struct Moby *moby, struct Vars *vars, int (*target)(struct Moby *), void (*leave)(struct Moby *), float low, float high);
extern void func_149858(struct Owner *owner, int index);
extern int func_179088(struct Moby *moby);
extern void func_17A3F0(struct Moby *moby, unsigned char state);
extern int func_17A710(struct Moby *moby);
extern unsigned char func_17A768(struct Moby *moby);
extern int func_17AA40(struct Moby *moby);
extern int func_17AB88(struct Moby *moby);
extern void func_17AC40(struct Moby *moby);
extern int func_1870F0(char *body, struct Moby *moby, float lift);
extern void func_188A18(struct Moby *moby, struct Vec3 *out);
extern void func_188A38(struct Moby *moby, struct Vec3 *before, struct Vec3 *origin, struct Vec3 *directions, char **particles, int spawn);
extern void func_188BD0(struct Moby *moby, char **particles);
extern void func_188C18(struct Moby *moby, char **particles);
extern int func_188C78(struct Moby *moby, char **particles);
extern float func_1894C0(void);
extern float func_189518(void);
extern void func_1895D0(struct Moby *moby, struct Blend *blend);

static inline float Random(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline unsigned char IsZero(float x)
{
    if (!(fabsf(x) <= 1e-5f))
        return 0;
    return 1;
}

static inline float Amount(int column)
{
    return D_001D0250[D_001D1A20 - 16].second[column];
}

static inline void Play(struct Moby *moby, int animation, float start)
{
    func_06F370(moby, animation, 0.125f, 0, 1, start);
}

static inline void PlayRandom(struct Moby *moby, int animation, float start)
{
    func_06F370(moby, animation, 0.125f, 0, 1, start);
    moby->animation->speed = func_1894C0();
}

static inline void PlayFor(struct Moby *moby, int animation, float low, float high)
{
    PlayRandom(moby, animation, 0.0f);
    moby->timer = Random(low, high);
}

static inline void SetHome(struct Moby *moby, struct Data *data)
{
    data->home_x = moby->position.x;
    data->home_z = moby->position.z;
}

static inline unsigned int CountMembers(struct Owner *owner)
{
    struct Group *group = owner->group;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (group->members[i].moby != 0)
            count++;
    }
    return count;
}

static inline struct Member *GetMember(struct Owner *owner, int index)
{
    return &owner->group->members[index];
}

static inline void Reached(struct Moby *moby)
{
    void (*reached)(struct Moby *moby) = moby->type->callbacks->reached;

    if (reached != 0)
        reached(moby);
}

static inline void Release(struct Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_085D88(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_179450(struct Moby *moby)
{
    struct Vec3 before;
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    unsigned int i;
    int found;

    data->updated = 1;
    func_188A18(moby, &before);
    data->clock += (1.0f / 25.0f);
    switch (moby->state) {
    case 1:
        func_17A3F0(moby, 9);
        data->start_state = 9;
        SetHome(moby, data);
        data->index = func_1496F0(vars->owner, moby, vars, func_179088, func_17AC40, 0.5f, 0.75f);
        break;
    case 0:
        func_17A3F0(moby, 7);
        data->start_state = 7;
        SetHome(moby, data);
        data->index = func_1496F0(vars->owner, moby, vars, func_179088, func_17AC40, 0.5f, 0.75f);
        break;
    case 7:
        if (func_17A710(moby))
            func_17A3F0(moby, 10);
        break;
    case 8:
        found = 0;
        for (i = 0; i < CountMembers(vars->owner); i++) {
            if (GetMember(vars->owner, i)->moby->type->tag == 0xAF517A7D) {
                found = 1;
                break;
            }
        }
        if (!found)
            vars->ranged = 0;
        func_17A3F0(moby, func_17A768(moby));
        break;
    case 9:
        if (func_17A710(moby)) {
            func_17A3F0(moby, 10);
            break;
        }
        if (moby->phase == 0) {
            if (func_02D2C8(1.2f, vars, moby, D_001D8A08, func_17AB88(moby))) {
                moby->phase = 1;
                PlayRandom(moby, 1, 0.0f);
            }
            Reached(moby);
        } else if (moby->phase == 1) {
            if (func_06F218(moby, 0)) {
                moby->phase = 2;
                PlayFor(moby, 0, 0.0f, 6.0f);
            }
        } else if (moby->phase == 2) {
            moby->timer -= (1.0f / 25.0f);
            if (moby->timer <= 0.0f) {
                func_17AA40(moby);
                Play(moby, 10, 0.0f);
                moby->phase = 0;
            }
        }
        break;
    case 10:
        if (!func_17A710(moby)) {
            func_17A3F0(moby, 13);
            break;
        }
        func_013160(moby, &vars->heading[0], &vars->heading[1], &data->target->position.x, D_001D8A44);
        if (moby->phase == 0) {
            moby->timer -= (1.0f / 25.0f);
            if (moby->timer <= 0.0f)
                moby->phase = 1;
        } else if (func_06F218(moby, 0)) {
            func_17A3F0(moby, func_17A768(moby));
        }
        break;
    case 11:
        if (moby->phase == 0) {
            if (func_06F218(moby, 0)) {
                func_188BD0(moby, data->particles);
                moby->phase = 1;
            }
        } else if (func_188C78(moby, data->particles)) {
            func_17A3F0(moby, func_17A768(moby));
        }
        func_188A38(moby, &before, &data->origin, data->directions, data->particles, 0);
        break;
    case 12:
        if (!func_17A710(moby)) {
            func_1494E8(vars->owner, data->index);
            func_17A3F0(moby, 13);
            break;
        }
        if (moby->phase == 0) {
            int state = func_1493E8(vars->owner, data->index);

            if (state == 2) {
                moby->phase = 1;
            } else if (state == 3) {
                PlayRandom(moby, 0, 0.0f);
                moby->phase = 3;
            } else {
                func_02D2C8(1.2f, vars, moby, D_001D8A38, func_17AB88(moby));
                Reached(moby);
            }
        } else if (moby->phase == 1) {
            if (func_013160(moby, &vars->heading[0], &vars->heading[1], &data->target->position.x, D_001D8A44) >= 0.96f) {
                PlayRandom(moby, 3, 0.0f);
                moby->animation->speed = 1.3f;
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            func_013160(moby, &vars->heading[0], &vars->heading[1], &data->target->position.x, D_001D8A44);
            if (!data->fired && func_06F1F0(moby) > 0.76666665f) {
                if (func_013D50(moby, data->target, 0.3f, 9.0f, 0.96f)) {
                    data->target->type->hit(data->target, 2, 1, &moby->position, &moby->direction, moby, Amount(1));
                    data->fired = 1;
                }
            }
            if (func_06F218(moby, 0)) {
                float start = 0.0f;

                Play(moby, 0, start);
                moby->timer = start;
                moby->phase = 4;
                data->fired = 0;
            }
        } else if (moby->phase == 3) {
            int state = func_1493E8(vars->owner, data->index);

            if (state == 2) {
                moby->phase = 1;
            } else if (state == 1) {
                Play(moby, 9, 0.0f);
                moby->phase = 0;
            }
        } else if (moby->phase == 4) {
            moby->timer += (1.0f / 25.0f);
            if (func_189518() <= moby->timer) {
                if (func_1493E8(vars->owner, data->index) == 2) {
                    Play(moby, 3, 0.0f);
                    moby->phase = 1;
                } else {
                    Play(moby, 9, 0.0f);
                    moby->phase = 0;
                }
            }
        }
        break;
    case 13:
        if (moby->phase == 0) {
            if (func_06F218(moby, 0)) {
                moby->phase = 1;
                vars->x = data->home_x;
                vars->z = data->home_z;
                Play(moby, 9, 0.0f);
            }
        } else if (moby->phase == 1) {
            if (!func_02D2C8(1.2f, vars, moby, D_001D8A38, func_17AB88(moby)))
                func_17A3F0(moby, data->start_state);
            Reached(moby);
        }
        if (func_17A710(moby))
            func_17A3F0(moby, 12);
        break;
    case 14:
        if (func_06F218(moby, 0))
            func_17A3F0(moby, data->last_state);
        break;
    case 15:
        if (moby->phase == 0) {
            moby->timer += (1.0f / 25.0f);
            if (moby->timer >= 2.0f) {
                moby->timer = 0.0f;
                moby->phase = 1;
                func_06F370(moby, 5, 0.125f, 0, 1, moby->timer);
                moby->animation->speed = func_1894C0();
            } else if (func_1870F0(data->body, moby, 1.0f)) {
                moby->timer = 0.0f;
                moby->phase = 1;
                func_06F370(moby, 5, 0.125f, 0, 1, moby->timer);
                moby->animation->speed = func_1894C0();
            }
        } else if (moby->phase == 1) {
            moby->timer += (1.0f / 25.0f);
            if (moby->timer >= 2.0f) {
                moby->timer = 0.0f;
                moby->phase = 2;
                func_06F370(moby, 6, 0.125f, 0, 1, moby->timer);
                moby->animation->speed = func_1894C0();
            } else if (func_1870F0(data->body, moby, 1.0f)) {
                float start = 0.0f;

                moby->phase = 2;
                PlayRandom(moby, 6, start);
                moby->timer = start;
            }
        } else if (func_06F218(moby, 0)) {
            if (IsZero(moby->timer)) {
                moby->flags |= 0x40;
                func_063998(moby, &D_001D9920, &D_001C5610);
            }
            moby->timer += (0.11111111f * STEP);
            if (moby->timer >= 1.0f) {
                func_188C18(moby, data->particles);
                Release(&D_001DE778[data->pool], &data->handle);
                func_149858(vars->owner, data->index);
                return;
            }
            moby->color = (moby->color & 0xFFFFFF) | ((int)(moby->timer * 255.0f) << 24);
        }
        break;
    }
    if (moby->state != 11 && moby->state != 14 && data->armed) {
        if (vars->owner->state == 4)
            func_188C18(moby, data->particles);
        else
            func_188A38(moby, &before, &data->origin, data->directions, data->particles, 1);
    }
    if (vars->shaded) {
        if (data->index != 0xFF)
            GetMember(vars->owner, data->index)->flags |= 4;
        if (func_075B30(vars->shade, &moby->position.x)) {
            vars->shaded = 0;
            if (data->index != 0xFF)
                GetMember(vars->owner, data->index)->flags &= ~4;
        }
    } else if (vars->grounded) {
        func_1895D0(moby, &data->ground);
    }
}
