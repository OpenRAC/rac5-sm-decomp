/* RAC5 role
 * Symbol: func_173D18
 * Name: SetCrateTeleporterState
 * Kind: inferred
 * Subsystem: Moby / CrateTeleporter
 * Confidence: medium
 * Behavior: Changes the state of the crate teleporter: starts its effects,
 *   or creates the requested object and reports it.
 * Evidence: Its case table has 5 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x173D18; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x173D18 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Entry {
    char pad00[0x24];
    int id;
    char pad28[0x1C];
};

struct Table {
    char pad00[0x34];
    struct Entry *entries;
    unsigned int count;
};

struct Data {
    char effect[0x60];
    struct Moby *crate;
    unsigned int kind;
    void (*notify)(int argument, struct Moby *moby);
    int argument;
};

struct Moby {
    char pad00[0x10];
    struct Vec3 up;
    char pad1C[0x14];
    struct Vec3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[0x14];
    float timer;
};

extern char D_00269FA8[];
extern float D_00269F88[];
extern char D_00261B08[];
extern struct Table *D_0024FC50;
extern int D_00269FC0[];
extern int D_00269FD0[];
extern void func_07C820(struct Data *data, void *setup, struct Vec3 *point, struct Moby *a, struct Moby *b);
extern void func_07CA28(void *context, struct Moby *moby, int mode, void *first, struct Vec3 *second);
extern struct Moby *func_0844E0(struct Entry *entry, int size, struct Moby *owner, int flag);

static inline void AddScaled(struct Vec3 *out, struct Vec3 *a, struct Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline struct Entry *FindEntry(struct Table *table, int id)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id) {
            return &table->entries[i];
        }
    }
    return 0;
}

static inline struct Moby *Create(int id, int size, struct Moby *owner)
{
    struct Entry *entry = FindEntry(D_0024FC50, id);

    if (entry == 0) {
        return 0;
    }
    return func_0844E0(entry, size, owner, 255);
}

void func_173D18(struct Moby *moby, unsigned char state)
{
    struct Data *data = moby->data;
    struct Vec3 point;

    switch (state) {
    case 0:
        data->crate = 0;
        break;
    case 1:
        AddScaled(&point, &moby->position, &moby->up, 4.0f);
        func_07C820(data, D_00269FA8, &point, moby, moby);
        moby->timer = 30.0f;
        break;
    case 2:
        AddScaled(&point, &moby->position, &moby->up, 10.0f);
        func_07CA28(D_00269F88, moby, 1, D_00261B08, &point);
        moby->timer = D_00269F88[2] * 30.0f;
        break;
    case 3:
        if (data->kind != 0) {
            data->crate = Create(D_00269FC0[data->kind], D_00269FD0[data->kind], moby);
        }
        if (data->notify != 0) {
            data->notify(data->argument, data->crate);
        }
        data->notify = 0;
        data->argument = 0;
        break;
    case 4:
        moby->timer = 0.0f;
        break;
    }
    moby->state = state;
}
