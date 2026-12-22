/* RAC5 role
 * Symbol: func_19C7E8
 * Name: SetPathEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy that follows a path: resolves its
 *   links, starts the animation of the new state and releases the matrix it
 *   held.
 * Evidence: Its case table has 16 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19C7E8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19C7E8 */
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

struct Vars {
    float x;
    float z;
    char pad08[0x24];
    int target;
    char pad30[8];
    char *route;
    struct Path *path;
    char *owner;
    char pad44[0xD];
    unsigned char landed;
};

struct Data {
    char pad00[0x7C];
    char matrix[0x16];
    unsigned char hover;
    unsigned char hold;
    char pad94[1];
    unsigned char point;
};

struct Animation {
    char pad00[8];
    float speed;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    unsigned char phase;
    char pad47[1];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern int D_0024FC54;
extern int rand(void);
extern int func_093F10(struct Animation *animation, void *matrix);
extern void func_0845F8(struct Moby *moby, int notify);
extern void func_084AC8(struct Moby *moby, float start, unsigned int animation);
extern int func_183368(int target, struct Moby *moby, struct Vars *vars, float low, float high);
extern float func_084B98(struct Moby *moby, unsigned int animation);
extern void func_084C98(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_19D080(struct Moby *moby, int side);

static inline int Resolve(char **pointer)
{
    if (*pointer == 0) {
        return 0;
    }
    *pointer = (char *)(D_0024FC54 + (int)*pointer);
    return 1;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline void SetTarget(struct Vars *vars, struct Point *point)
{
    vars->x = point->x;
    vars->z = point->z;
}

void func_19C7E8(struct Moby *moby, int state)
{
    struct Vars *vars;
    struct Data *data;

    if (state == moby->state && (unsigned char)state >= 6) {
        return;
    }
    vars = moby->vars;
    data = moby->data;
    if (moby->state == 12 && (data->hold == 1 || data->hold == 2)) {
        func_093F10(moby->animation, data->matrix);
    }
    switch (state) {
    case 1:
        if (Resolve(&vars->route) == 0 || Resolve(&vars->owner) == 0) {
            func_0845F8(moby, 1);
            return;
        }
        data->point = 0;
        SetTarget(vars, &((struct Path *)vars->route)->points[1]);
        break;
    case 2:
        if (vars->path == 0) {
            func_0845F8(moby, 1);
            return;
        }
        break;
    case 6:
        func_084AC8(moby, 0.0f, 6);
        moby->animation->speed = 0.0f;
        break;
    case 7:
        data->hover = func_183368(vars->target, moby, vars, 0.75f, 1.0f);
        break;
    case 8:
        if (vars->landed != 0) {
            func_084B98(moby, 7);
            moby->phase = 0;
        } else {
            func_084AC8(moby, 0.0f, 8);
            moby->phase = 0;
        }
        break;
    case 9:
        SetTarget(vars, &vars->path->points[data->point]);
        func_084C98(moby, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        func_084C98(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 11:
        func_084C98(moby, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        if (func_19D080(moby, 0) != 0) {
            moby->phase = 1;
        } else {
            moby->phase = 0;
            moby->timer = RandomRange(1.0f, 1.5f);
        }
        data->hold = 0;
        func_084C98(moby, 7, 0.125f, 0, 1, 0.0f);
        break;
    case 13:
        moby->phase = 0;
        moby->timer = 0.0f;
        func_084C98(moby, 0, 0.125f, 0, 1, moby->timer);
        break;
    case 14:
        func_084C98(moby, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 15:
        moby->flags |= 0x40008;
        break;
    case 0:
    case 3:
    case 4:
    case 5:
        break;
    }
    moby->state = state;
}
