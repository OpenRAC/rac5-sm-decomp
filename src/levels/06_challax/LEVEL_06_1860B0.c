/* RAC5 role
 * Symbol: func_1860B0
 * Name: SetCarrierEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy that can carry an object: drops
 *   what it holds, sets its path target, starts the animation of the new state
 *   and releases the carried object.
 * Evidence: Its case table has 17 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1860B0; one complete USA placement
 */

/* LEVEL_06.REL:0x1860B0 */
struct Point {
    float x;
    float y;
    float z;
    float w;
};

struct Path {
    char pad00[4];
    struct Point *points;
};

struct Moby;

struct Vars {
    float x;
    float z;
    char pad08[0x21];
    unsigned char mode;
    char pad2A[0xE];
    struct Path *spawn;
    struct Path *path;
    char pad40[4];
    struct Moby *passenger;
};

struct Data {
    char pad00[0xA4];
    char *effect;
    char padA8[4];
    struct Moby *weapon;
    float speed;
    char padB4[0xC];
    float target[3];
    char padCC[4];
    int elapsed;
    unsigned char nextState;
    char padD5[2];
    unsigned char point;
    char padD8[1];
    signed char kind;
    unsigned char turn;
};

struct Moby {
    char pad00[0x30];
    float position[4];
    char pad40[5];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

struct Handler {
    char pad00[4];
    void (*release)(struct Moby *moby);
    char pad08[8];
};

extern struct Handler D_002122F8[];
extern void func_07A718(char *effect);
extern void func_187528(struct Moby *moby);
extern void func_076738(struct Moby *moby, float start, unsigned int animation);
extern void func_076908(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern float *func_018B60(void);
extern int func_187AE0(struct Moby *moby, int collected);
extern void func_076268(struct Moby *moby, int notify);

static inline void SetTarget(struct Vars *vars, struct Point *point)
{
    vars->x = point->x;
    vars->z = point->z;
}

static inline void Copy(float *to, float *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

static inline void ReleaseEffect(char **effect)
{
    if (*effect != 0) {
        func_07A718(*effect);
        *effect = 0;
    }
}

static inline struct Handler *GetHandler(int kind)
{
    return &D_002122F8[kind];
}

void func_1860B0(struct Moby *moby, int state)
{
    struct Vars *vars;
    struct Data *data;

    if (state == moby->state) {
        return;
    }
    vars = moby->vars;
    data = moby->data;
    if (moby->state == 11) {
        ReleaseEffect(&data->effect);
        func_187528(moby);
    }
    if (moby->state == 13) {
        func_187528(moby);
    }
    switch (state) {
    case 6:
        func_076738(moby, 0.0f, 8);
        moby->phase = 0;
        data->point = 0;
        SetTarget(vars, &vars->spawn->points[1]);
        break;
    case 7:
        SetTarget(vars, &vars->path->points[data->point]);
        func_076908(moby, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        func_076908(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        func_076908(moby, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        func_076908(moby, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 11:
        data->turn = 1;
        moby->phase = 0;
        data->elapsed = 0;
        data->speed = 25.0f;
        Copy(data->target, func_018B60());
        data->target[1] = moby->position[1] + 1.2f;
        func_076908(moby, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_076908(moby, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 13:
        if (vars->passenger == 0) {
            func_187AE0(moby, 1);
            moby->state = 13;
            func_1860B0(moby, 9);
            data->nextState = 8;
        } else {
            vars->mode = 3;
            data->turn = 2;
            moby->phase = 0;
            func_076908(moby, 0, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 14:
        moby->phase = 0;
        moby->timer = 0.0f;
        func_076908(moby, 1, 0.125f, 0, 1, moby->timer);
        break;
    case 15:
        func_076908(moby, moby->state == 13 ? 11 : 9, 0.125f, 0, 1, 0.0f);
        break;
    case 16:
        if (vars->passenger != 0) {
            vars->passenger->flags &= ~0x400;
            GetHandler(data->kind)->release(vars->passenger);
            vars->passenger = 0;
        }
        if (data->weapon != 0) {
            func_076268(data->weapon, 1);
        }
        moby->flags |= 8;
        func_076908(moby, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    moby->state = state;
}
