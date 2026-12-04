/* USA LEVEL_17.REL 0x14F928, 816-byte body.
 * Measured pinned links 800 bytes with 195 differing words.
 * The first differing byte is at +0x8.
 * Trace the extra A1 and F12 live values through the release callback, then recover the original bounds-helper scheduling.
 */
typedef struct Obj Obj;
typedef struct Link Link;

typedef struct {
    char prefix[0xc];
    unsigned int at0c, at10, at14;
    char padding18[0x1c];
} ModelEntry;

typedef struct {
    char prefix[4];
    ModelEntry *entries;
    char padding08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char bytes[0x68];
} Pool;

struct Link {
    Link *next;
    char padding04[8];
    unsigned short flags;
    unsigned char padding0e, pool;
    Obj *boundsObject;
    Link **previous;
};

typedef struct {
    Obj *target;
    char padding04[4];
    float at08;
    char padding0c[0x28];
    Link link;
    char padding4c[0x18];
    unsigned char locked;
} State;

struct Obj {
    char padding00[0x40];
    Model *model;
    unsigned char modelIndex, mode;
    char padding46[0x12];
    State *data;
    char padding5c[8];
    unsigned int flags;
    char padding68[8];
    float timer;
};

extern Pool D_001CF6F8[];
extern void func_14FC58(Obj *obj);
extern void func_1505B8(Obj *obj);
extern void func_06FF78(Obj *obj);
extern void func_150628(Obj *obj, float step);
extern int func_1501B0(Obj *obj);
extern void func_1503C0(Obj *obj);
extern void func_150D08(Obj *obj);
extern int func_074FD0(void *low, void *high, Obj *obj);
extern void func_086B98(Pool *pool, Link *link, float *low, float *high,
                        unsigned int flags);

static inline unsigned int boundsFlags(Obj *obj)
{
    unsigned int objectFlags = obj->flags;
    Model *model = obj->model;
    ModelEntry *entry = &model->entries[obj->modelIndex];
    unsigned int flags = (objectFlags & 0x1420U) | (entry->at0c ? 0x81U : 1U);

    if (entry->at10)
        flags |= 0x100U;
    if (entry->at14)
        flags |= 0x200U;
    if (model->kind == 1)
        flags |= 0x800U;
    if (objectFlags & 8U)
        flags |= 0x400U;
    return flags;
}

static inline void unlink(Link *link)
{
    if (link->previous) {
        *link->previous = link->next;
        if (link->next)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void func_14F928(Obj *obj, float step)
{
    State *state = obj->data;
    unsigned char mode = obj->mode;
    Link *link;
    float low[4], high[4];
    unsigned int flags;

    if (mode == 1) {
        func_14FC58(obj);
        if (10.0f < obj->timer) {
            state->target = 0;
            state->locked = 0;
            func_1505B8(obj);
            return;
        }
    } else if (mode == 0 || mode == 2) {
        float interval = mode == 0 ? 0.5f : 0.8f;
        if (interval < obj->timer) {
            func_14FC58(obj);
            obj->timer -= interval;
        }
    } else if (mode == 3) {
        func_06FF78(obj);
        return;
    }

    func_150628(obj, step);
    if (obj->data->at08 == 0.0f && obj->mode != 1)
        return;

    link = &state->link;
    link->flags = boundsFlags(obj) | 0x1008U;
    if (func_1501B0(obj))
        return;

    func_1503C0(obj);
    func_150D08(obj);
    flags = boundsFlags(obj) | 0x1010U;
    if (func_074FD0(low, high, link->boundsObject)) {
        int pool = 8.0f < high[0] - low[0] || 8.0f < high[2] - low[2];
        unlink(link);
        link->pool = pool;
        func_086B98(&D_001CF6F8[pool], link, low, high, flags);
    } else {
        unlink(link);
    }
}
