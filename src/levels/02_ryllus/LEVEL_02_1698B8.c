/* RAC5 role
 * Symbol: func_1698B8
 * Name: SetGroupEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy: leaves its slot in the group,
 *   stops its movement, starts the animation of the new state and passes a
 *   color by state group.
 * Evidence: Its case table has 24 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1698B8; one complete USA placement
 */

/* LEVEL_02.REL:0x1698B8 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Animation {
    char pad00[8];
    float speed;
};

struct Motion {
    char pad00[0x10];
    float speed;
    float lift;
    char pad18[8];
    float turn;
    float tilt;
};

struct Vars {
    char pad00[0x10];
    void *owner;
    char pad14[0xC];
    struct Motion motion;
    char pad48[0x10];
    unsigned char index;
    unsigned char flags;
};

struct Moby;

struct Data {
    char pad00[0x2C];
    struct Vec last;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    char pad46[2];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

extern int rand(void);
extern void func_16BF78(void *owner, unsigned char index);
extern void func_083428(struct Moby *moby, float start, unsigned int animation);
extern unsigned char func_034688(struct Motion *motion, struct Vec *position, int flag);
extern void func_0835F8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_083710(struct Moby *moby);
extern void func_16AF00(struct Moby *moby, unsigned int color);

static inline int RandomInt(int range, int low)
{
    int r = rand();

    return r % range + low;
}

static inline void Stop(struct Motion *motion)
{
    motion->turn = 0.0f;
    motion->tilt = 0.0f;
    motion->speed = 0.0f;
    motion->lift = 0.0f;
}

static inline void Copy(struct Vec *to, struct Vec *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void func_1698B8(struct Moby *moby, unsigned char from, unsigned char to)
{
    struct Vars *vars;
    float start;

    if (from == to) {
        return;
    }
    vars = moby->vars;
    if (from >= 6 && from <= 8 && !(to >= 6 && to <= 8)) {
        func_16BF78(vars->owner, vars->index);
    } else if (from >= 11 && from <= 13 && !(to >= 11 && to <= 13)) {
        func_16BF78(vars->owner, vars->index);
    }
    if (from == 0) {
        moby->animation->speed = 1.0f;
    }
    switch (to) {
    case 0:
        func_083428(moby, 0.0f, 3);
        moby->animation->speed = 0.0f;
        Stop(&vars->motion);
        break;
    case 17:
        Stop(&vars->motion);
    case 7:
        func_0835F8(moby, 5, 0.15f, 0, 1, 0.0f);
        break;
    case 12:
        func_0835F8(moby, 6, 0.15f, 0, 1, 0.0f);
        break;
    case 22:
        func_034688(&moby->vars->motion, &moby->position, 0);
    case 3:
    case 8:
        if ((vars->flags & 4) != 0) {
            return;
        }
        Stop(&moby->vars->motion);
        if (from == 7) {
            moby->timer = RandomInt(15, 15);
            func_0835F8(moby, 3, 0.15f, 0, 1, 0.0f);
        } else if (func_083710(moby) != 4) {
            moby->timer = 2147483647.0f;
            func_0835F8(moby, 4, 0.15f, 0, 1, 0.0f);
        }
        break;
    case 13:
        func_0835F8(moby, 0, 0.15f, 0, 1, 0.0f);
        break;
    case 20:
        vars->motion.speed = 0.0f;
        vars->motion.lift = 0.0f;
        start = vars->motion.speed;
        func_0835F8(moby, 2, 0.15f, 0, 1, start);
        moby->timer = start;
        Copy(&moby->data->last, &moby->position);
        break;
    case 21:
        vars->motion.speed = 0.0f;
        vars->motion.lift = 0.0f;
        start = vars->motion.speed;
        func_0835F8(moby, 2, 0.15f, 0, 1, start);
        moby->timer = start;
        break;
    case 23:
        moby->flags |= 8;
        break;
    }
    if (to == 3) {
        func_16AF00(moby, 0xCC00FFFF);
    } else if (to >= 6 && to <= 8) {
        func_16AF00(moby, 0xCC00FF00);
    } else if (to >= 11 && to <= 13) {
        func_16AF00(moby, 0xCC0000FF);
    } else if (to >= 16 && to <= 18) {
        func_16AF00(moby, 0xCCFF0000);
    }
    moby->state = to;
}
