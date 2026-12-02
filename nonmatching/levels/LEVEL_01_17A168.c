/* USA LEVEL_01.REL:0x17A168, measured with the pinned compiler.
 * 492 of 496 bytes, 96 differing words, first at +0x00.
 * Recover proxy operand lifetimes and the rand call schedule.
 */
typedef struct Obj Obj;

typedef struct ModelRecord {
    char pad_00[0xC];
    void *first_link;
    void *second_link;
    int tag;
    char pad_18[0x1C];
} ModelRecord;

typedef struct Model {
    char pad_00[4];
    ModelRecord *records;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Proxy {
    int active;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char far;
    Obj *owner;
    int link;
} Proxy;

typedef struct State {
    char pad_00[4];
    Proxy proxy;
    float scale;
    float interval;
    char pad_24[0xA0];
    unsigned char counters[3];
} State;

typedef struct PoolEntry {
    char reserved[0x68];
} PoolEntry;

struct Obj {
    char pad_00[0x40];
    Model *model;
    unsigned char index;
    char pad_45[2];
    unsigned char state_byte;
    char pad_48[0x10];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

extern PoolEntry D_0022F6F8[];
extern int func_081D90(void *, void *, void *);
extern void func_095570(PoolEntry *, Proxy *, float *, float *, unsigned int);
extern void func_17A960(Obj *);
extern int rand(void);

/* The proxy flags and pool layout also appear in LEVEL_01:0x156F50. */
int func_17A168(Obj *obj)
{
    State *state = obj->state;
    Proxy *proxy;
    ModelRecord *record;
    unsigned int base;
    unsigned int flags;
    float low[4];
    float high[4];
    unsigned int i;

    obj->state_byte = 1;
    obj->flags |= 0x81000;
    proxy = &state->proxy;
    obj->timer = 450.0f;
    proxy->owner = obj;
    proxy->kind = 2;
    proxy->link = 0;
    proxy->active = 0;

    record = &obj->model->records[obj->index];
    base = obj->flags & 0x1420;
    flags = base | 1;
    if (record->first_link)
        flags = base | 0x81;
    if (record->second_link)
        flags |= 0x100;
    if (record->tag)
        flags |= 0x200;
    if (obj->model->kind == 1)
        flags |= 0x800;
    if (obj->flags & 8)
        flags |= 0x400;
    flags |= 0x10;

    if (func_081D90(low, high, proxy->owner) != 0) {
        int far = high[0] - low[0] > 8.0f || high[2] - low[2] > 8.0f;

        proxy->far = far;
        func_095570(&D_0022F6F8[far], proxy, low, high, flags);
    }

    state->scale = 0.1f;
    func_17A960(obj);
    state->interval = 2.5f + ((float)rand() * 0x1p-31f) * 0.5f;
    for (i = 0; i < 3; ++i)
        state->counters[i] = 0;
    return 1;
}
