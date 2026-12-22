/* RAC5 role
 * Symbol: func_173170
 * Name: SetSteeringEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy: resets its steering, starts the
 *   animation of the new state and gives up its handle in the last state.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x173170; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x173170 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Vars {
    float x;
    float z;
    float speed;
    float turn;
    char pad10[0xC];
    float roll;
    float rollSpeed;
    float lean;
};

struct Data {
    unsigned short handle;
    char pad02[1];
    unsigned char pool;
    char pad04[0x30];
    struct Vec direction;
    char pad40[6];
    unsigned char lastState;
};

struct Moby {
    char pad00[0x20];
    struct Vec direction;
    char pad2C[4];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    unsigned int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

struct Pool {
    char pad00[0x68];
};

extern struct Pool D_00244FF8[];
extern struct Vec D_0022CB78;
extern int func_173A10(struct Moby *moby);
extern void func_07EE90(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_0976E0(struct Pool *pool, unsigned int handle);

static inline void Copy(struct Vec *to, struct Vec *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline void Release(struct Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_0976E0(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_173170(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;

    if (moby->state == state) {
        return;
    }
    switch (state) {
    case 4:
        func_07EE90(moby, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        func_173A10(moby);
        func_07EE90(moby, 12, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        break;
    case 6:
        func_07EE90(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 7:
        moby->phase = 0;
        func_07EE90(moby, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
    case 9:
        vars->roll = 0.0f;
        vars->lean = 0.0f;
        vars->rollSpeed = 0.0f;
        vars->speed = 0.0f;
        vars->turn = 0.0f;
        moby->phase = 0;
        func_07EE90(moby, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        vars->roll = 0.0f;
        vars->lean = 0.0f;
        vars->rollSpeed = 0.0f;
        vars->speed = 0.0f;
        vars->turn = 0.0f;
        func_07EE90(moby, 5, 0.125f, 0, 1, vars->roll);
        moby->phase = 0;
        break;
    case 11:
        if (moby->state == 6) {
            data->lastState = 8;
        } else {
            data->lastState = moby->state;
        }
        func_07EE90(moby, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        func_07EE90(moby, 2, 0.125f, 0, 1, 0.0f);
        Release(&D_00244FF8[data->pool], &data->handle);
        moby->timer = 0.0f;
        moby->flags |= 0x40;
        moby->color = 0xFFFFFFFF;
        break;
    case 13:
        moby->phase = 0;
        Copy(&data->direction, &D_0022CB78);
        func_07EE90(moby, 4, 0.125f, 0, 1, 0.0f);
        break;
    }
    moby->state = state;
}
