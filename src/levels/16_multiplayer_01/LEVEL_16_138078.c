/* RAC5 role
 * Symbol: func_138078
 * Name: UpdateCrabMP
 * Kind: descriptive
 * Subsystem: Moby / CrabMP
 * Confidence: high
 * Behavior: Updates a multiplayer crab: runs the handler of the current
 *   state, stops its sound when the animation changes and removes it when it
 *   falls out of the level.
 * Evidence: It is the registered update callback of the class CrabMP
 *   (config/levels/class_callbacks.tsv). It calls func_1387E0
 *   (UpdateAttachedObject), func_013150 (SteerTowardPointAndGetFacing). Its
 *   case table has 23 entries. The meaning of the single states is read from
 *   the called functions only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x138078; one complete USA placement
 */

/* LEVEL_16.REL:0x138078 */
struct Entry {
    char pad00[0x19];
    unsigned char alert;
    char pad1A[2];
};

struct Owner {
    char pad00[0x58];
    struct Entry *entries;
};

struct Vars {
    char pad00[8];
    float path[1];
    float node[9];
    struct Owner *owner;
};

struct Target {
    char pad00[0x30];
    float position[4];
};

struct Data {
    char pad00[0x10];
    unsigned short handle;
    char pad12[1];
    unsigned char pool;
    char pad14[0x20];
    float goal[8];
    int delay;
    struct Target *target;
    char pad5C[4];
    void *sound;
    char pad64[0xB];
    unsigned char lastState;
    unsigned char index;
};

struct Moby {
    char pad00[0x30];
    float position[4];
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
};

struct Pool {
    char pad00[0x68];
};

extern char D_001D2054[];
extern char D_001D20D0[];
extern struct Pool D_001DE3F8[];
extern void func_1394D0(struct Moby *moby, unsigned char from, unsigned char to);
extern void func_138EA8(struct Moby *moby);
extern void func_138730(struct Moby *moby);
extern void func_138798(struct Moby *moby);
extern void func_1387E0(struct Moby *moby);
extern void func_138A20(struct Moby *moby);
extern void func_1390C8(struct Moby *moby);
extern void func_138C00(struct Moby *moby);
extern void func_138C98(struct Moby *moby);
extern void func_1391F8(struct Moby *moby);
extern void func_139310(struct Moby *moby);
extern void func_139280(struct Moby *moby);
extern float func_013150(struct Moby *moby, float *path, float *node, float *target, void *table);
extern void func_013260(struct Moby *moby, float *path, float *node, float *target, void *table);
extern int func_06FB50(struct Moby *moby, int flag);
extern void func_06FCA8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern int func_139988(struct Moby *moby);
extern int func_06FDC0(struct Moby *moby);
extern void func_086440(struct Pool *pool, unsigned int handle);
extern void func_14B0E0(struct Owner *owner, int index);
extern void SND_StopPositionalSound__FP14SND_Positionalb(void *sound, int now);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline void Release(struct Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_086440(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_138078(struct Moby *moby)
{
    struct Data *data = moby->data;
    struct Vars *vars = moby->vars;
    int animation;
    int next;

    data->delay--;
    if (vars->owner != 0 && moby->state == 4 && GetEntry(vars->owner, data->index)->alert == 1) {
        func_1394D0(moby, moby->state, 23);
    }
    switch (moby->state) {
    case 4:
        func_138EA8(moby);
        break;
    case 5:
        func_138730(moby);
        break;
    case 6:
        func_138798(moby);
        break;
    case 9:
        if (func_013150(moby, vars->path, vars->node, data->target->position, D_001D2054) >= 0.9f) {
            func_1394D0(moby, moby->state, 10);
        }
        break;
    case 10:
        if (func_06FB50(moby, 0) != 0) {
            func_06FCA8(moby, 6, 0.15f, 0, 1, 0.0f);
        }
        break;
    case 11:
        func_1387E0(moby);
        break;
    case 12:
        func_138A20(moby);
        break;
    case 13:
        func_1390C8(moby);
        break;
    case 22:
        func_138C00(moby);
        break;
    case 15:
        func_138C98(moby);
        break;
    case 25:
        func_1391F8(moby);
        break;
    case 23:
        func_139310(moby);
        break;
    case 24:
        func_013260(moby, vars->path, vars->node, data->goal, D_001D20D0);
        if (func_06FB50(moby, 0) != 0) {
            if (data->lastState == 8) {
                func_1394D0(moby, moby->state, 8);
            } else {
                next = func_139988(moby);
                func_1394D0(moby, moby->state, next);
            }
        }
        break;
    case 14:
        next = func_139988(moby);
        func_1394D0(moby, moby->state, next);
        break;
    case 26:
        func_139280(moby);
        break;
    }
    animation = func_06FDC0(moby);
    if (animation != 15 && animation != 18 && data->sound != 0) {
        SND_StopPositionalSound__FP14SND_Positionalb(data->sound, 1);
        data->sound = 0;
    }
    if (animation == 8 && moby->position[1] < -100.0f) {
        Release(&D_001DE3F8[data->pool], &data->handle);
        func_14B0E0(vars->owner, data->index);
    }
}
