/* RAC5 role
 * Symbol: func_18EBB0
 * Name: SetPathEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy that follows a path: places it at
 *   its path point, stops it, starts the animation of the new state and
 *   updates its linked object and its sound.
 * Evidence: Its case table has 18 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18EBB0; one complete USA placement
 */

/* LEVEL_01.REL:0x18EBB0 */
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Path {
    char pad00[4];
    struct Vec4 *points;
};

struct Vars {
    char pad00[0x10];
    float speed;
    float lift;
    char pad18[8];
    float turn;
    float lean;
    char pad28[0x68];
    struct Path *path;
};

struct Data {
    char pad000[0x4A0];
    int delay;
    void *linked;
    void *sound;
    char pad4AC[0x4C];
    unsigned char point;
};

struct Moby {
    char pad00[0x30];
    struct Vec4 position;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
};

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

extern struct Sound *D_00208724;
extern int rand(void);
extern void func_07CB58(struct Moby *moby, float start, unsigned int animation);
extern void func_0320E0(struct Vars *vars, struct Vec4 *target, struct Vec4 *position);
extern void func_07CD28(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_18DA70(void *linked, unsigned char mode);
extern void func_0809D0(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern int func_014058(struct Vec4 *position, int b, int c, float radius);
extern void SND_StopPositionalSound__FP14SND_Positionalb(void *sound, int now);

static inline int RandomInt(int range, int low)
{
    int r = rand();

    return r % range + low;
}

static inline void PlaySound(struct Moby *moby, struct Sound *sound, void **handle)
{
    if (sound != 0) {
        func_0809D0(moby, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline void SetPoint(struct Vec4 *out, struct Vec4 *point)
{
    out->x = point->x;
    out->y = point->y;
    out->z = point->z;
    out->w = 1.0f;
}

static inline void GoToPoint(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    struct Vec4 target;

    SetPoint(&target, &vars->path->points[data->point]);
    func_0320E0(vars, &target, &moby->position);
}

void func_18EBB0(struct Moby *moby, unsigned char from, unsigned char to)
{
    struct Vars *vars;
    struct Data *data;

    if (from == to) {
        return;
    }
    vars = moby->vars;
    data = moby->data;
    switch (to) {
    case 0:
        to = 6;
        func_07CB58(moby, 0.0f, 8);
        GoToPoint(moby);
        break;
    case 1:
        vars->turn = 0.0f;
        vars->lean = 0.0f;
        vars->speed = 0.0f;
        vars->lift = 0.0f;
        func_07CD28(moby, 4, 0.15f, 0, 1, vars->turn);
        data->delay = RandomInt(30, 15);
        break;
    case 2:
        func_07CD28(moby, RandomInt(3, 5), 0.15f, 0, 1, 0.0f);
        break;
    case 4:
        vars->turn = 0.0f;
        vars->lean = 0.0f;
        func_07CD28(moby, 9, 0.15f, 0, 1, vars->turn);
        break;
    case 5:
        func_07CD28(moby, 8, 0.15f, 0, 1, 0.0f);
        break;
    case 6:
        func_07CD28(moby, 8, 0.15f, 0, 1, 0.0f);
        break;
    case 7:
    case 10:
        vars->turn = 0.0f;
        vars->lean = 0.0f;
        func_07CD28(moby, 9, 0.15f, 0, 1, vars->turn);
        break;
    case 8:
    case 11:
        vars->speed = 0.0f;
        vars->lift = 0.0f;
        func_07CD28(moby, 2, 0.15f, 0, 1, vars->speed);
        func_18DA70(data->linked, 1);
        break;
    case 9:
    case 12:
        func_07CD28(moby, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 13:
        func_07CD28(moby, 1, 0.15f, 0, 1, 0.0f);
        func_18DA70(data->linked, 4);
        break;
    case 14:
        vars->turn = 0.0f;
        vars->lean = 0.0f;
        vars->speed = 0.0f;
        vars->lift = 0.0f;
        func_07CD28(moby, 10, 0.15f, 0, 1, vars->turn);
        break;
    case 15:
        PlaySound(moby, D_00208724, &data->sound);
        break;
    case 16:
        SND_StopPositionalSound__FP14SND_Positionalb(data->sound, 1);
        func_07CD28(moby, 12, 0.15f, 0, 1, 0.0f);
        func_014058(&moby->position, 0, 1, 2.0f);
        break;
    case 17:
        vars->turn = 0.0f;
        vars->lean = 0.0f;
        vars->speed = 0.0f;
        vars->lift = 0.0f;
        func_07CD28(moby, 3, 0.15f, 0, 1, vars->turn);
        func_18DA70(data->linked, 0);
        break;
    case 3:
        break;
    }
    moby->state = to;
}
