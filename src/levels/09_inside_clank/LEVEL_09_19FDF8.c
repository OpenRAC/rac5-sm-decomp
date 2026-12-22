/* RAC5 role
 * Symbol: func_19FDF8
 * Name: SetGroupEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy: starts the animation of the new
 *   state, joins or leaves its group and gives up its collision handle.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x19FDF8; one complete USA placement
 */

/* LEVEL_09.REL:0x19FDF8 */
struct Animation {
    char pad00[8];
    float speed;
};

struct Entry {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
};

struct Owner {
    char pad00[0x58];
    struct Entry *entries;
};

struct Vars {
    float x;
    float z;
    char pad08[0x24];
    struct Owner *owner;
};

struct Vec {
    float x;
    float y;
    float z;
};

struct Data {
    unsigned short handle;
    char pad02[1];
    unsigned char pool;
    char pad04[0x20];
    float homeX;
    float homeZ;
    char pad2C[0x20];
    struct Vec origin;
    struct Vec directions[1];
    char pad64[4];
    char *targets[0x10];
    char padA8[2];
    unsigned char index;
    char padAB[1];
    unsigned char lastState;
    unsigned char armed;
};

struct Moby {
    char pad00[0x20];
    struct Vec direction;
    char pad2C[4];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    unsigned char phase;
    char pad47[1];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    struct Data *data;
    char pad5C[0x14];
    float timer;
};

struct Pool {
    char pad00[0x68];
};

extern struct Pool D_00216E78[];
extern int func_1A05D8(struct Moby *moby);
extern void func_0797A8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_1B5D08(struct Moby *moby, struct Vec *origin, char **targets, struct Vec *directions, int count);
extern void func_1604D0(struct Owner *owner, int index);
extern float func_1B6858(void);
extern void func_160648(struct Owner *owner, int index);
extern void func_091FB0(struct Pool *pool, unsigned int handle);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline void Release(struct Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_091FB0(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_19FDF8(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;

    if (moby->state == state) {
        return;
    }
    switch (state) {
    case 5:
        func_0797A8(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1B6858();
        break;
    case 6:
        func_0797A8(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1B6858();
        break;
    case 7:
        func_1A05D8(moby);
        func_0797A8(moby, 10, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        break;
    case 8:
        func_0797A8(moby, 2, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1B6858();
        break;
    case 9:
        func_1B5D08(moby, &data->origin, data->targets, data->directions, 1);
        data->armed = 1;
        moby->phase = 0;
        func_0797A8(moby, 7, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1B6858();
        break;
    case 10:
        func_1604D0(vars->owner, data->index);
        moby->phase = 0;
        func_0797A8(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 11:
        if (moby->state != 12) {
            func_0797A8(moby, 1, 0.125f, 0, 1, 0.0f);
            moby->animation->speed = func_1B6858();
            moby->phase = 0;
        } else {
            moby->phase = 1;
            vars->x = data->homeX;
            vars->z = data->homeZ;
            func_0797A8(moby, 9, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 12:
        if (moby->state == 8) {
            data->lastState = 10;
        } else {
            data->lastState = moby->state;
        }
        moby->phase = 0;
        func_0797A8(moby, 8, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1B6858();
        break;
    case 13:
        if (data->index != 255 && GetEntry(vars->owner, data->index)->flags & 1) {
            func_160648(vars->owner, data->index);
        }
        moby->timer = 0.0f;
        func_0797A8(moby, 4, 0.125f, 0, 1, moby->timer);
        moby->animation->speed = func_1B6858();
        Release(&D_00216E78[data->pool], &data->handle);
        moby->phase = 0;
        break;
    case 14:
        vars->x = moby->position.x + moby->direction.x * 3.0f;
        vars->z = moby->position.z + moby->direction.z * 3.0f;
        func_0797A8(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 15:
        func_0797A8(moby, 3, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1B6858();
        break;
    }
    moby->state = state;
}
