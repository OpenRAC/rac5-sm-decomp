/* RAC5 role
 * Symbol: func_17A3F0
 * Name: SetGroupEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of a multiplayer enemy: starts the animation
 *   of the new state, joins or leaves its group and gives up its collision
 *   handle.
 * Evidence: Its case table has 9 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x17A3F0; one complete USA placement
 */

/* LEVEL_18.REL:0x17A3F0 */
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
    char *targets[0x11];
    unsigned char index;
    char padAD[1];
    unsigned char lastState;
    unsigned char armed;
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
    char pad5C[0x14];
    float timer;
};

struct Pool {
    char pad00[0x68];
};

extern struct Pool D_001DE778[];
extern int rand(void);
extern int func_17AA40(struct Moby *moby);
extern void func_06F370(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_188970(struct Moby *moby, struct Vec *origin, char **targets, struct Vec *directions, int count);
extern void func_149300(struct Owner *owner, int index);
extern float func_1894C0(void);
extern void func_1494E8(struct Owner *owner, int index);
extern void func_085D88(struct Pool *pool, unsigned int handle);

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
        func_085D88(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_17A3F0(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;

    if (moby->state == state) {
        return;
    }
    switch (state) {
    case 7:
        func_06F370(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1894C0();
        break;
    case 8:
        func_06F370(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1894C0();
        break;
    case 9:
        func_17AA40(moby);
        func_06F370(moby, 10, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        break;
    case 10:
        moby->phase = 0;
        moby->timer = RandomRange(0.0f, 0.75f);
        func_06F370(moby, 2, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1894C0();
        break;
    case 11:
        func_188970(moby, &data->origin, data->targets, data->directions, 1);
        data->armed = 1;
        moby->phase = 0;
        func_06F370(moby, 7, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1894C0();
        break;
    case 12:
        moby->phase = 0;
        func_06F370(moby, 9, 0.125f, 0, 1, 0.0f);
        func_149300(vars->owner, data->index);
        break;
    case 13:
        if (moby->state != 14) {
            func_06F370(moby, 1, 0.125f, 0, 1, 0.0f);
            moby->animation->speed = func_1894C0();
            moby->phase = 0;
        } else {
            moby->phase = 1;
            vars->x = data->homeX;
            vars->z = data->homeZ;
            func_06F370(moby, 9, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 14:
        if (moby->state == 10) {
            data->lastState = 12;
        } else {
            data->lastState = moby->state;
        }
        func_06F370(moby, 8, 0.125f, 0, 1, 0.0f);
        moby->animation->speed = func_1894C0();
        break;
    case 15:
        if (data->index != 255 && GetEntry(vars->owner, data->index)->flags & 1) {
            func_1494E8(vars->owner, data->index);
        }
        moby->timer = 0.0f;
        func_06F370(moby, 4, 0.125f, 0, 1, moby->timer);
        moby->animation->speed = func_1894C0();
        Release(&D_001DE778[data->pool], &data->handle);
        moby->phase = 0;
        break;
    }
    moby->state = state;
}
