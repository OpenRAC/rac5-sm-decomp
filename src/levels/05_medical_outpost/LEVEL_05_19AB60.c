/* RAC5 role
 * Symbol: func_19AB60
 * Name: SetTargetingObjectState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of a level object with a target position:
 *   updates its collision flags, picks a random delay and starts the animation
 *   of the new state.
 * Evidence: It calls func_082848 (RandomPointInEmitterShape). Its case table
 *   has 8 entries. The meaning of the single values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x19AB60; one complete USA placement
 */

/* LEVEL_05.REL:0x19AB60 */
struct Resource {
    char pad00[0xC];
    int field0C;
    int field10;
    int field14;
    char pad18[0x1C];
};

struct Model {
    char pad00[4];
    struct Resource *resources;
    char pad08[0x37];
    unsigned char solid;
};

struct Item {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
};

struct Pool {
    char pad00[0x64];
    struct Item *items;
};

struct Settings {
    char pad00[0x2C];
    float longest;
    float shortest;
};

struct Vars {
    char pad00[4];
    void *emitter;
};

struct Search {
    float delay;
    float elapsed;
    float angle;
    unsigned char done;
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
    char pad04[0xC];
    struct Vec target;
    char pad1C[4];
    int shots;
    char pad24[4];
    struct Search search;
    char pad38[1];
    unsigned char hit;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad3C[4];
    struct Model *model;
    unsigned char resource;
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

extern struct Pool D_0021B3F8[];
extern struct Settings D_001F7BC8;
extern int rand(void);
extern void func_07FE28(struct Moby *moby);
extern float func_07A298(struct Moby *moby, unsigned int animation);
extern void func_082848(void *emitter, struct Vec *out);
extern void func_07A398(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);

static inline float RandomRange(float low, float high)
{
    float range = high - low;
    float unit = rand() * 4.656613e-10f;

    return low + range * unit;
}

static inline unsigned int GetFlags(struct Moby *moby)
{
    struct Resource *resource = &moby->model->resources[moby->resource];
    unsigned int base = moby->flags & 0x1420;
    unsigned int other = base | 1;
    unsigned int flags = base | 0x81;

    if (resource->field0C == 0) {
        flags = other;
    }
    if (resource->field10 != 0) {
        flags |= 0x100;
    }
    if (resource->field14 != 0) {
        flags |= 0x200;
    }
    if (moby->model->solid == 1) {
        flags |= 0x800;
    }
    if (((unsigned int)moby->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline void SetItemFlags(struct Data *data, unsigned int flags)
{
    if (data->handle != 0xFFFF) {
        struct Item *item = &D_0021B3F8[data->pool].items[data->handle];

        item->flags = flags;
    }
}

static inline void StartSearch(struct Search *search)
{
    search->elapsed = 0.0f;
    search->done = 0;
    search->delay = RandomRange(D_001F7BC8.shortest, D_001F7BC8.longest);
    search->angle = 3.1415927f;
}

void func_19AB60(struct Moby *moby, int state)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;

    if (moby->state == state) {
        return;
    }
    if (moby->state == 5) {
        moby->flags &= ~0x40000;
    }
    switch (state) {
    case 2:
        func_07FE28(moby);
        moby->flags &= ~0x400;
        moby->flags |= 0x20;
        SetItemFlags(data, GetFlags(moby) | 0x1018);
        break;
    case 3:
        moby->flags &= ~0x10;
        moby->flags &= ~0x20;
        StartSearch(&data->search);
        moby->phase = 0;
        moby->flags |= 0x8000000;
        func_07A298(moby, 0);
        break;
    case 4:
        StartSearch(&data->search);
        moby->flags |= 0x8000000;
        break;
    case 5:
        moby->phase = 0;
        moby->timer = 0.0f;
        moby->flags |= 0x40000;
        data->hit = 0;
        func_07A398(moby, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        moby->phase = 0;
        moby->timer = 0.0f;
        func_07A398(moby, 2, 0.125f, 0, 1, moby->timer);
        break;
    case 7:
        func_082848(vars->emitter, &data->target);
        data->target.y = moby->position.y;
        moby->timer = 0.0f;
        data->shots = 0;
        func_07A398(moby, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 8:
        func_07A398(moby, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        moby->flags |= 0x408;
        func_07A398(moby, 7, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        break;
    }
    moby->state = state;
}
