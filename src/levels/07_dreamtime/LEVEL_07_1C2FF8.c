/* RAC5 role
 * Symbol: func_1C2FF8
 * Name: SetGroupEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy: starts the animation of the new
 *   state, joins or leaves its group and gives up its collision handle.
 * Evidence: Its case table has 12 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C2FF8; one complete USA placement
 */

/* LEVEL_07.REL:0x1C2FF8 */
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

struct Moby;

struct Vars {
    float x;
    float z;
    char pad08[0x24];
    struct Owner *owner;
    char pad30[0x10];
    struct Moby *target;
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
    unsigned char index;
    char padA9[1];
    unsigned char lastState;
    unsigned char armed;
};

struct Moby {
    char pad00[0x30];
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

extern struct Pool D_00244FF8[];
extern int rand(void);
extern int func_1C37A8(struct Moby *moby);
extern void func_07EE90(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_1DBD58(struct Moby *moby, struct Vec *origin, char **targets, struct Vec *directions, int count);
extern void func_174E98(struct Owner *owner, int index);
extern float func_1DC8A8(void);
extern void func_175010(struct Owner *owner, int index);
extern void func_0976E0(struct Pool *pool, unsigned int handle);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline void Release(struct Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_0976E0(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_1C2FF8(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;

    if (moby->state == state) {
        return;
    }
    switch (state) {
    case 7:
        func_07EE90(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1DC8A8();
        break;
    case 8:
        func_07EE90(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1DC8A8();
        break;
    case 9:
        func_1C37A8(moby);
        func_07EE90(moby, 10, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        break;
    case 10:
        moby->phase = 0;
        moby->timer = RandomRange(0.0f, 0.75f);
        func_07EE90(moby, 2, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1DC8A8();
        break;
    case 11:
        func_1DBD58(moby, &data->origin, data->targets, data->directions, 1);
        data->armed = 1;
        moby->phase = 0;
        func_07EE90(moby, 7, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1DC8A8();
        break;
    case 12:
        moby->phase = 0;
        func_07EE90(moby, 9, 0.125f, 0, 1, 0.0f);
        func_174E98(vars->owner, data->index);
        break;
    case 13:
        if (moby->state != 14) {
            func_07EE90(moby, 1, 0.125f, 0, 1, 0.0f);
            moby->animation->speed = func_1DC8A8();
            moby->phase = 0;
        } else {
            moby->phase = 1;
            vars->x = data->homeX;
            vars->z = data->homeZ;
            func_07EE90(moby, 9, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 14:
        if (moby->state == 10) {
            data->lastState = 12;
        } else {
            data->lastState = moby->state;
        }
        func_07EE90(moby, 8, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1DC8A8();
        break;
    case 15:
        if (data->index != 255 && GetEntry(vars->owner, data->index)->flags & 1) {
            func_175010(vars->owner, data->index);
        }
        moby->timer = 0.0f;
        func_07EE90(moby, 4, 0.125f, 0, 1, moby->timer);
        moby->animation->speed = func_1DC8A8();
        Release(&D_00244FF8[data->pool], &data->handle);
        moby->phase = 0;
        break;
    case 16:
        moby->phase = 0;
        func_07EE90(moby, 11, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1DC8A8();
        break;
    case 17:
        moby->phase = 0;
        func_07EE90(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 18:
        vars->x = vars->target->position.x;
        vars->z = vars->target->position.z;
        moby->phase = 0;
        func_07EE90(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    }
    moby->state = state;
}
