/* RAC5 role
 * Symbol: func_16E148
 * Name: UpdateSumoNinjaMP
 * Kind: descriptive
 * Subsystem: Moby / SumoNinjaMP
 * Confidence: high
 * Behavior: Updates a multiplayer sumo ninja: runs the handler of the
 *   current state and requests the next one when its timer or animation is
 *   over.
 * Evidence: It is the registered update callback of the class SumoNinjaMP
 *   (config/levels/class_callbacks.tsv). It calls func_16F578
 *   (UpdateChaseTarget), func_0130F0 (SteerTowardPointAndGetFacing). Its case
 *   table has 20 entries. The meaning of the single states is read from the
 *   called functions only.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16E148; one complete USA placement
 */

/* LEVEL_17.REL:0x16E148 */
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
    float goal[7];
    unsigned short handle;
    char pad1E[1];
    unsigned char pool;
    char pad20[0x30];
    struct Target *target;
    unsigned char index;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[8];
    int flags;
    union {
        unsigned int color;
        unsigned char channel[4];
    } tint;
    char pad6C[4];
    float timer;
};

struct Pool {
    char pad00[0x68];
};

extern char D_001C9FF4[];
extern char D_001C9F88[];
extern int D_001B7548;
extern struct Pool D_001CF6F8[];
extern int func_170938(struct Moby *moby);
extern int func_170488(struct Moby *moby);
extern void func_16F0C8(struct Moby *moby);
extern void func_16F578(struct Moby *moby);
extern void func_16F840(struct Moby *moby);
extern void func_16FA48(struct Moby *moby);
extern void func_16FC48(struct Moby *moby);
extern void func_16FEA8(struct Moby *moby);
extern void func_1700B0(struct Moby *moby);
extern void func_1701F8(struct Moby *moby);
extern float func_0130F0(struct Moby *moby, float *path, float *node, float *target, void *table);
extern void func_013200(struct Moby *moby, float *path, float *node, float *target, void *table);
extern int func_070188(struct Moby *moby, int flag);
extern int func_16ECE0(struct Moby *moby);
extern int func_0704F0(struct Moby *moby);
extern int func_070540(struct Moby *moby);
extern void func_0703D8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_16E838(struct Moby *moby, unsigned char from, unsigned char to);
extern void func_086E80(struct Pool *pool, unsigned int handle);
extern void func_1441B8(struct Owner *owner, int index);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline void Release(struct Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_086E80(pool, *handle);
        *handle = 0xFFFF;
    }
}

void func_16E148(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    int next;
    int alpha;

    moby->timer -= 1.0f;
    switch (moby->state) {
    case 2:
        if (func_170938(moby) != 0) {
            func_16E838(moby, moby->state, 5);
        } else if (GetEntry(vars->owner, data->index)->alert == 1) {
            func_16E838(moby, moby->state, 4);
        } else if (moby->timer <= 0.0f) {
            func_16E838(moby, moby->state, 3);
        }
        break;
    case 3:
        func_16F0C8(moby);
        break;
    case 4:
        func_16F578(moby);
        break;
    case 5:
        if (moby->timer <= 0.0f) {
            func_16E838(moby, moby->state, 6);
        }
        break;
    case 6:
        if (func_170488(moby) == 0) {
            func_16E838(moby, moby->state, 3);
        } else if (func_0130F0(moby, vars->path, vars->node, data->target->position, D_001C9FF4) >= 0.9f) {
            func_16E838(moby, moby->state, 7);
        }
        break;
    case 7:
    case 10:
    case 16:
        if (func_070188(moby, 0) != 0) {
            next = func_16ECE0(moby);
            func_16E838(moby, moby->state, next);
        }
        break;
    case 8:
        if (func_070188(moby, 0) != 0) {
            func_16E838(moby, moby->state, 9);
        }
        break;
    case 9:
        func_16F840(moby);
        break;
    case 11:
        func_16FA48(moby);
        break;
    case 12:
        func_16FC48(moby);
        break;
    case 13:
        func_16FEA8(moby);
        break;
    case 14:
        func_1700B0(moby);
        break;
    case 15:
        next = func_16ECE0(moby);
        if (next == 15) {
            if (func_0704F0(moby) != 6 && func_070540(moby) == 0) {
                func_0703D8(moby, 6, 0.25f, 0, 1, 0.0f);
            }
        } else {
            func_16E838(moby, moby->state, next);
        }
        break;
    case 17:
        func_013200(moby, vars->path, vars->node, data->goal, D_001C9F88);
        if (func_070188(moby, 0) != 0) {
            next = func_16ECE0(moby);
            func_16E838(moby, moby->state, next);
        }
        break;
    case 19:
        func_1701F8(moby);
        break;
    case 20:
        if (func_070188(moby, 0) != 0) {
            func_16E838(moby, moby->state, 21);
        }
        break;
    case 21:
        moby->flags |= 0x40;
        alpha = moby->tint.channel[3];
        alpha -= D_001B7548;
        if (alpha <= 0) {
            Release(&D_001CF6F8[data->pool], &data->handle);
            func_1441B8(vars->owner, data->index);
        } else {
            moby->tint.color = (alpha << 24) | 0xFFFFFF;
        }
        break;
    }
}
