/* RAC5 role
 * Symbol: func_16B290
 * Name: UpdateGuardModes
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Steps a creature through six modes: waiting for an order, moving
 *   to a target point, preparing, attacking, resting and leaving. It leaves
 *   this behaviour through func_16A9E8 when func_16BD30 fails. During the
 *   attack animation it tests for contact between 0.3 and 0.633 seconds and
 *   passes a tuning value to func_019A48. When it is more than about 0.7 units
 *   off its target point it goes back to the waiting mode with animation 3.
 * Evidence: func_16BC90 supplies the target point, func_07A398 starts an
 *   animation, func_07A140 reports its end, and func_15FCA0 returns the order
 *   code for a member of the group. The creature type and the names of the
 *   modes are inferred.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16B290; one complete USA placement
 */

/* LEVEL_05.REL:0x16B290 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Setup {
    char pad00[0x2C];
    void *group;
} Setup;

typedef struct State {
    char pad00[0x18];
    float height;
    char pad1C[0x74];
    unsigned char member;
} State;

typedef struct Creature {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[6];
    unsigned char mode;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[0x14];
    float timer;
} Creature;

typedef struct Limits {
    char pad00[0x14];
    float height;
} Limits;

typedef struct Tuning {
    char pad00[0x20];
    float values[1][4][4];
} Tuning;

extern Limits *D_002213DC;
extern char D_001F6A50[];
extern Tuning D_00208D00;
extern int D_002096F0;

extern int func_16BD30(Creature *o);
extern void func_16A9E8(Creature *o, int mode);
extern void func_16BC90(Creature *o, Vec4 *target);
extern int func_15FCA0(void *group, int member);
extern void func_16BD60(Creature *o, int flag);
extern Vec4 *func_0198F0(void);
extern int func_01EBC0(Vec4 *out, Vec4 *normal, float radius, Vec4 *from, int a, int b);
extern void func_07A398(Creature *o, int animation, float blend, int a, int b, float start);
extern int func_16AEA0(Creature *o, char *settings, float speed, float range);
extern float func_16B780(Creature *o, Vec4 *target, char *settings);
extern int func_07A140(Creature *o, int flag);
extern float func_07A118(Creature *o);
extern int func_014AE8(Creature *o, float height, float range, float facing);
extern int func_0270A8(void);
extern int func_019A48(int a, int b, Vec4 *pos, Vec4 *direction, Creature *o, float damage, float lift);
extern float func_025C08(void);

static __inline__ float DistanceSquared(Vec4 *a, Vec4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void Copy(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ float GetTuning(int column)
{
    return D_00208D00.values[D_002096F0 - 1][func_0270A8()][column];
}

static __inline__ void Play(Creature *o, int animation, float blend, float time)
{
    func_07A398(o, animation, blend, 0, 1, time);
}

static __inline__ void SetMode(Creature *o, int mode, float time)
{
    o->timer = time;
    o->mode = mode;
}

static __inline__ void Rest(Creature *o)
{
    float time = 0.0f;

    Play(o, 0, 0.125f, time);
    SetMode(o, 4, time);
}

void func_16B290(Creature *o)
{
    Setup *setup = o->setup;
    State *state = o->state;
    Vec4 target;
    unsigned char home;
    unsigned char reset;

    if (!func_16BD30(o)) {
        func_16A9E8(o, 10);
        return;
    }
    home = 1;
    reset = 0;
    if (o->mode != 0) {
        func_16BC90(o, &target);
        if (DistanceSquared(&target, &o->pos) > 0.5f)
            home = 0;
    }
    if (o->mode == 0) {
        Vec4 normal;
        int order = func_15FCA0(setup->group, state->member);

        func_16BD60(o, 0);
        state->height = func_0198F0()->y + D_002213DC->height * 0.75f;
        if (func_01EBC0(&target, &normal, 0.5f, &o->pos, 0x1868, 0))
            Copy(&o->pos, &target);
        if (order == 2) {
            o->mode = 1;
        } else if (order == 3) {
            Play(o, 2, 0.5f, 0.0f);
            o->mode = 5;
        } else {
            func_16AEA0(o, D_001F6A50, 0.13333334f, 0.5f);
        }
    } else if (o->mode == 1) {
        func_16BC90(o, &target);
        if (func_16B780(o, &target, D_001F6A50) >= 0.95f) {
            Play(o, 5, 0.125f, 0.0f);
            o->mode = 2;
        } else {
            reset = home ^ 1;
        }
    } else if (o->mode == 2) {
        float time;

        func_16BC90(o, &target);
        func_16B780(o, &target, D_001F6A50);
        if (func_07A140(o, 0)) {
            if (!home)
                reset = 1;
            else
                Rest(o);
        }
        time = func_07A118(o);
        if (time >= 0.3f && time <= 0.6333333f) {
            if (func_014AE8(o, 1.25f, 3.0f, 0.94f)) {
                float damage = GetTuning(0);

                func_019A48(2, 2, &o->pos, &o->forward, o, damage, 0.0f);
                o->mode = 3;
            }
        }
    } else if (o->mode == 3) {
        if (func_07A140(o, 0))
            Rest(o);
    } else if (o->mode == 4) {
        o->timer += 0.033333335f;
        if (o->timer >= func_025C08() * 0.5f)
            o->mode = 0;
        else
            reset = home ^ 1;
    } else if (o->mode == 5) {
        if (func_15FCA0(setup->group, state->member) != 3)
            if (func_07A140(o, 1))
                reset = 1;
    }
    if (reset) {
        o->mode = 0;
        Play(o, 3, 0.125f, 0.0f);
    }
}
