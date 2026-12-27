/* RAC5 role
 * Symbol: func_19EDF0
 * Name: ShockSoldier01_Update
 * Kind: descriptive
 * Subsystem: Enemies / Shock Soldier
 * Confidence: high
 * Behavior: Runs one frame of the state machine of the enemy. The first
 *   states store the home position, take a slot in the group of the owner and
 *   start the way in; later ones idle, turn to the target, warn the group,
 *   shoot, walk to the slot of the group and attack there, go back home,
 *   recover from a hit, fall and fade out. After the state the four spark
 *   effects are moved while the enemy is armed, the shade flag of its slot is
 *   set from a volume and the height is blended to the ground.
 * Evidence: The class table names this slot ShockSoldier01::update.
 *   func_19FDF8 enters a state, func_1A0790 follows the waypoints, func_1607E0
 *   and func_160548 give the group slot and its status, func_0198A0 deals the
 *   amount of the level table D_00203A00 and func_079108 removes the object.
 *   The names of single states are read from these calls and not confirmed.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1A0298
 */

/* LEVEL_09.REL:0x1A0298 */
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

struct ClassCallbacks {
    char pad_00[0x28];
    void (*reached)(struct Moby *moby);
};

struct Class {
    char pad_00[0x10];
    ClassCallbacks *callbacks;
    char pad_14[0x10];
    unsigned int tag;
};

struct Member {
    struct Moby *moby;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[3];
};

struct Group {
    Member members[12];
    char pad_150[0x0A];
    unsigned char pending;
};

struct Owner {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    Group *group;
};

struct TriggerVolume;

struct Vars {
    float x;
    float z;
    float heading[2];
    TriggerVolume *shade;
    char pad_14[0x18];
    Owner *owner;
    int visible;
    char pad_34[0x10];
    unsigned char ranged;
    char pad_45[2];
    unsigned char shaded;
    unsigned char on_path;
    unsigned char grounded;
};

struct Blend {
    float from;
    float to;
    float t;
};

struct Data {
    char pad_00[0x24];
    float home_x;
    float home_z;
    char pad_2C[4];
    char body[0x1C];
    Vec3 origin;
    char *particles[4];
    Vec3 directions[4];
    float clock;
    Blend ground;
    unsigned char updated;
    char pad_A9;
    unsigned char index;
    unsigned char start_state;
    unsigned char last_state;
    unsigned char armed;
};

struct Moby {
    char pad_00[0x20];
    Vec3 direction;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[4];
    Class *type;
    char pad_44;
    unsigned char state;
    unsigned char phase;
    char pad_47;
    Animation *animation;
    char pad_4C[8];
    Vars *vars;
    Data *data;
    char pad_5C[8];
    int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
};

struct Amounts {
    float first[2][4];
    float second[2][4];
};

struct WaypointPath;
struct Shape;
struct Trail;

extern "C" {
extern int D_002043F0;
extern Amounts D_00203A00[];
extern char D_0020F630[];
extern char D_0020F660[];
extern char D_0020F66C[];
extern char D_0020F690[];
extern Shape D_00211D40;
extern Trail D_001F8F60;

extern int rand(void);
extern float fabsf(float x);
extern float func_013708(Moby *moby, float *x, float *z, char *steer);
extern int func_014820(Moby *moby, float height, float limit, float threshold);
extern int func_0198A0(int event, int kind, float amount, Vec3 *position, Vec3 *direction, Moby *from, float lift);
extern float *func_019740(void);
extern int func_027298(void);
extern void func_06FD90(Moby *moby, Shape *shape, Trail *trail);
extern void func_079108(Moby *moby, int notify);
extern float func_079528(Moby *moby);
extern int func_079550(Moby *moby, int next);
extern void func_0797A8(Moby *moby, unsigned int animation, float blend, int first, int second, float start);
extern int func_0810E8(const TriggerVolume *volume, const float *point);
extern int func_160548(Owner *owner, int index);
extern void func_160648(Owner *owner, int index);
extern int func_1607E0(Owner *owner, Moby *moby, Vars *vars, float low, float high);
extern void func_19FDF8(Moby *moby, unsigned char state);
extern int func_1A0148(Moby *moby);
extern unsigned char func_1A01B0(Moby *moby);
extern int func_1A05D8(Moby *moby);
extern int func_1A0790(Moby *moby, char *move, float *goal);
extern int func_1B4348(char *body, Moby *moby, float lift);
extern void func_1B5DB0(Moby *moby, Vec3 *out);
extern void func_1B5DD0(Moby *moby, Vec3 *before, Vec3 *origin, Vec3 *directions, char **particles, int spawn);
extern void func_1B5F68(Moby *moby, char **particles);
extern void func_1B5FB0(Moby *moby, char **particles);
extern int func_1B6010(Moby *moby, char **particles);
extern float func_1B6858(void);
extern float func_1B68B0(void);
extern void func_1B6968(Moby *moby, Blend *blend);
}

static inline float Random(float low, float span)
{
    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static inline bool IsZero(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static inline float Amount(int column)
{
    return D_00203A00[D_002043F0 - 1].second[func_027298()][column];
}

static inline void Play(Moby *moby, int animation, float start = 0.0f)
{
    func_0797A8(moby, animation, 0.125f, 0, 1, start);
}

static inline void PlayRandom(Moby *moby, int animation, float start = 0.0f)
{
    func_0797A8(moby, animation, 0.125f, 0, 1, start);
    moby->animation->speed = func_1B6858();
}

static inline void SetHome(Moby *moby, Data *data)
{
    data->home_x = moby->position.x;
    data->home_z = moby->position.z;
}

static inline unsigned int CountMembers(Owner *owner)
{
    Group *group = owner->group;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (group->members[i].moby != 0)
            count++;
    }
    return count;
}

static inline Member *GetMember(Owner *owner, int index)
{
    return &owner->group->members[index];
}

static inline void Reached(Moby *moby)
{
    void (*reached)(Moby *moby) = moby->type->callbacks->reached;

    if (reached != 0)
        reached(moby);
}

static inline void SetVector(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void PlayFor(Moby *moby, int animation, float low, float span)
{
    PlayRandom(moby, animation);
    moby->timer = Random(low, span);
}

extern "C" void func_19EDF0(Moby *moby)
{
    Vec3 before;
    Vec3 home; /* stored in one state and never read */
    Vars *vars = moby->vars;
    Data *data = moby->data;
    unsigned int i;
    bool found;

    data->clock += (1.0f / 25.0f);
    data->updated = 1;
    func_1B5DB0(moby, &before);
    switch (moby->state) {
    case 1:
        func_19FDF8(moby, 7);
        data->start_state = 7;
        SetHome(moby, data);
        data->index = func_1607E0(vars->owner, moby, vars, 0.5f, 0.75f);
        break;
    case 0:
        func_19FDF8(moby, 5);
        data->start_state = 5;
        SetHome(moby, data);
        data->index = func_1607E0(vars->owner, moby, vars, 0.5f, 0.75f);
        break;
    case 2:
        data->start_state = 5;
        SetHome(moby, data);
        Play(moby, 10);
        if (vars->visible == 0)
            moby->flags |= 0x10;
        func_19FDF8(moby, 14);
        break;
    case 3:
        data->start_state = 15;
        SetHome(moby, data);
        data->index = func_1607E0(vars->owner, moby, vars, 0.5f, 0.75f);
        func_19FDF8(moby, 15);
        break;
    case 5:
        if (func_1A0148(moby))
            func_19FDF8(moby, 8);
        break;
    case 6:
        found = false;
        for (i = 0; i < CountMembers(vars->owner); i++) {
            if (GetMember(vars->owner, i)->moby->type->tag == 0x36582BC7) {
                found = true;
                break;
            }
        }
        if (!found)
            vars->ranged = 0;
        func_19FDF8(moby, func_1A01B0(moby));
        break;
    case 7:
        if (func_1A0148(moby)) {
            func_19FDF8(moby, 8);
            break;
        }
        if (moby->phase == 0) {
            if (func_1A0790(moby, D_0020F630, func_019740())) {
                moby->phase = 1;
                PlayRandom(moby, 1);
            }
            Reached(moby);
        } else if (moby->phase == 1) {
            if (func_079550(moby, 0)) {
                moby->phase = 2;
                PlayFor(moby, 0, 0.0f, 6.0f);
            }
        } else if (moby->phase == 2) {
            moby->timer -= (1.0f / 25.0f);
            if (moby->timer <= 0.0f) {
                func_1A05D8(moby);
                Play(moby, 10);
                moby->phase = 0;
            }
        }
        break;
    case 8:
        func_013708(moby, &vars->heading[0], &vars->heading[1], D_0020F66C);
        if (func_079550(moby, 0))
            func_19FDF8(moby, func_1A01B0(moby));
        break;
    case 9:
        if (moby->phase == 0) {
            if (func_079550(moby, 0)) {
                func_1B5F68(moby, data->particles);
                moby->phase = 1;
            }
        } else if (func_1B6010(moby, data->particles)) {
            func_19FDF8(moby, func_1A01B0(moby));
        }
        func_1B5DD0(moby, &before, &data->origin, data->directions, data->particles, 0);
        break;
    case 10:
        if (!func_1A0148(moby)) {
            func_160648(vars->owner, data->index);
            func_19FDF8(moby, 11);
            break;
        }
        if (moby->phase == 0) {
            int state = func_160548(vars->owner, data->index);

            if (state == 2) {
                moby->phase = 1;
            } else if (state == 3) {
                PlayRandom(moby, 0);
                moby->phase = 3;
            } else if (func_1A0790(moby, D_0020F660, func_019740()) == 2) {
                PlayRandom(moby, 0);
                moby->phase = 3;
            } else {
                Reached(moby);
            }
        } else if (moby->phase == 1) {
            if (func_013708(moby, &vars->heading[0], &vars->heading[1], D_0020F66C) >= 0.9599999785423279f) {
                Play(moby, 3);
                moby->animation->speed = 1.2999999523162842f;
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            func_013708(moby, &vars->heading[0], &vars->heading[1], D_0020F690);
            if (func_079528(moby) > 0.7666666507720947f) {
                if (func_014820(moby, 0.30000001192092896f, 9.0f, 0.9599999785423279f))
                    func_0198A0(2, 1, Amount(2), &moby->position, &moby->direction, moby, 0.75f);
            }
            if (func_079550(moby, 0)) {
                float start = 0.0f;

                Play(moby, 0, start);
                moby->timer = start;
                moby->phase = 4;
            }
        } else if (moby->phase == 3) {
            if (vars->on_path) {
                int result = func_1A0790(moby, D_0020F660, func_019740());

                if (result == 0) {
                    moby->phase = 1;
                } else if (result == 1) {
                    Play(moby, 9);
                    moby->phase = 0;
                }
            } else {
                int state = func_160548(vars->owner, data->index);

                if (state == 2) {
                    moby->phase = 1;
                } else if (state == 1) {
                    Play(moby, 9);
                    moby->phase = 0;
                }
            }
        } else if (moby->phase == 4) {
            moby->timer += (1.0f / 25.0f);
            if (func_1B68B0() <= moby->timer) {
                if (func_160548(vars->owner, data->index) == 2) {
                    Play(moby, 3);
                    moby->phase = 1;
                } else {
                    Play(moby, 9);
                    moby->phase = 0;
                }
            }
        }
        break;
    case 11:
        if (func_1A0148(moby)) {
            func_19FDF8(moby, func_1A01B0(moby));
            break;
        }
        if (moby->phase == 0) {
            if (func_079550(moby, 0)) {
                moby->phase = 1;
                vars->x = data->home_x;
                vars->z = data->home_z;
                Play(moby, 9);
            }
        } else if (moby->phase == 1) {
            home.x = data->home_x;
            home.z = data->home_z;
            home.y = 0.0f;
            if (func_1A0790(moby, D_0020F660, func_019740()))
                Reached(moby);
            else
                func_19FDF8(moby, data->start_state);
        }
        break;
    case 12:
        if (moby->phase == 1)
            vars->owner->group->pending = 0;
        else
            moby->phase++;
        if (func_079550(moby, 0))
            func_19FDF8(moby, data->last_state);
        break;
    case 13:
        if (moby->phase == 0) {
            vars->owner->group->pending = 0;
            moby->timer += (1.0f / 25.0f);
            if (moby->timer >= 2.0f) {
                moby->timer = 0.0f;
                moby->phase = 1;
                func_0797A8(moby, 5, 0.125f, 0, 1, moby->timer);
                moby->animation->speed = func_1B6858();
            } else if (func_1B4348(data->body, moby, 1.0f)) {
                moby->timer = 0.0f;
                moby->phase = 1;
                func_0797A8(moby, 5, 0.125f, 0, 1, moby->timer);
                moby->animation->speed = func_1B6858();
            }
        } else if (moby->phase == 1) {
            moby->timer += (1.0f / 25.0f);
            if (moby->timer >= 2.0f) {
                moby->timer = 0.0f;
                moby->phase = 2;
                func_0797A8(moby, 6, 0.125f, 0, 1, moby->timer);
                moby->animation->speed = func_1B6858();
            } else if (func_1B4348(data->body, moby, 1.0f)) {
                float start = 0.0f;

                moby->phase = 2;
                PlayRandom(moby, 6, start);
                moby->timer = start;
            }
        } else if (func_079550(moby, 0)) {
            if (IsZero(moby->timer)) {
                moby->flags |= 0x40;
                func_06FD90(moby, &D_00211D40, &D_001F8F60);
            }
            moby->timer += (0.1111111119389534f * STEP);
            if (moby->timer >= 1.0f) {
                func_079108(moby, 1);
                return;
            }
            moby->color = (moby->color & 0xFFFFFF) | ((int)(moby->timer * 255.0f) << 24);
        }
        break;
    case 14:
        if (func_1A0790(moby, D_0020F660, 0) == 0) {
            data->index = func_1607E0(vars->owner, moby, vars, 0.5f, 0.75f);
            func_19FDF8(moby, 8);
        } else {
            Reached(moby);
        }
        break;
    case 15:
        if (moby->phase == 0) {
            if (func_079550(moby, 1)) {
                moby->timer = Random(0.0f, 3.0f);
                moby->phase = 1;
                PlayRandom(moby, 0);
            }
        } else {
            moby->timer -= (1.0f / 25.0f);
            if (moby->timer <= 0.0f) {
                moby->phase = 0;
                PlayRandom(moby, 3);
            }
        }
        if (func_1A0148(moby))
            func_19FDF8(moby, 8);
        break;
    }
    if (moby->state != 9 && moby->state != 12 && data->armed) {
        if (vars->owner->state == 4)
            func_1B5FB0(moby, data->particles);
        else
            func_1B5DD0(moby, &before, &data->origin, data->directions, data->particles, 1);
    }
    if (vars->shaded) {
        if (func_0810E8(vars->shade, &moby->position.x)) {
            if (data->index != 0xFF)
                GetMember(vars->owner, data->index)->flags &= ~4;
        } else {
            if (data->index != 0xFF)
                GetMember(vars->owner, data->index)->flags |= 4;
        }
    }
    if (vars->grounded)
        func_1B6968(moby, &data->ground);
}
