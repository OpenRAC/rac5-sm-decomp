/* RAC5 role
 * Symbol: func_1A2A20
 * Name: MungoCC::update
 * Kind: descriptive
 * Subsystem: Moby classes / MungoCC
 * Confidence: high
 * Behavior: Update of a controller with two states. In state 0 it adds up
 *   time while func_084588 returns 0 for its volume and the position from
 *   func_01A0E0, and enters state 1 when the delay has passed. In state 1 it
 *   plays two effects above the object, then creates an object of one of two
 *   classes, the second one only every few turns and when the object pool has
 *   a free entry, and keeps it in its data block. While that object lives it
 *   hits it when the source object comes within 4 units, and it returns to
 *   state 0 when the object is marked as removed. Returns nothing.
 * Evidence: The class table names this slot MungoCC::update. The class ids
 *   0x4A5B389E and 0x78F48A6C are looked up in the table at D_0021F410 and
 *   passed to func_07C350, func_084588 is the volume test, and func_01F118 and
 *   func_111788 are the distance tests against a list of shapes or one box.
 *   The names of the two classes are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A2A20; one complete USA placement
 */

/* LEVEL_03.REL:0x1A2A20 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    unsigned char count;
    char pad01[3];
    void *items;
} Shape;

typedef struct {
    char pad00[0x10];
    Shape *shape;
    void *box;
    char pad18[0x1C];
} Row;

typedef struct {
    char pad00[4];
    Row *rows;
    char pad08[0x18];
    int (*hit)(Obj *o, int a, int kind, Vec3 *point, Vec3 *dir, Obj *source, float force);
} Class;

typedef struct {
    float delay;
    void *volume;
    char pad08[0x99];
    unsigned char level;
} Setup;

typedef struct {
    char pad00[0x60];
    Obj *held;
    Obj *source;
    unsigned int count;
} State;

struct Obj {
    char pad00[0x10];
    Vec3 up;
    char pad1C[4];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Class *cls;
    unsigned char idx;
    unsigned char state;
    unsigned char step;
    char pad47[0xD];
    Setup *setup;
    State *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Def;

typedef struct {
    char pad00[0x34];
    Def *defs;
    unsigned int count;
} DefTable;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
    char pad68[0x18];
} Moby;

typedef struct {
    char pad00[0xC];
    Moby *items;
    char pad10[0x20];
    int count;
} MobyPool;

extern DefTable *D_0021F410;
extern MobyPool *D_003B2028;
extern unsigned int D_0023F288[];
extern char D_00221700[];
extern char D_00221720[];
typedef struct {
    float delay;
} Tuning;

extern Tuning D_00221708;
extern Vec3 D_00230D88;

extern float *func_01A0E0(void);
extern int func_01F118(float radius, Vec3 *pos, void *items, int count, Obj *o);
extern void func_0754F8(State *data, char *params, Vec3 *pos, Obj *a, Obj *b);
extern void func_0756A0(State *data);
extern void func_075700(char *context, Obj *o, int mode, Vec3 *first, Vec3 *second);
extern Obj *func_07C350(Def *def, unsigned int key, Obj *o, int alpha);
extern void func_07C468(Obj *o, int mode);
extern int func_084588(void *volume, float *point);
extern int func_111788(float radius, Vec3 *pos, void *box, Obj *o);

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ Def *FindDef(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_0021F410->count; i++) {
        if (D_0021F410->defs[i].id == id) {
            return &D_0021F410->defs[i];
        }
    }
    return 0;
}

static __inline__ Obj *Create(unsigned int id, unsigned int key, Obj *owner, int alpha)
{
    Def *def = FindDef(id);

    if (def == 0) {
        return 0;
    }
    return func_07C350(def, key, owner, alpha);
}

static __inline__ int CountFree(MobyPool *pool)
{
    Moby *moby = pool->items;
    Moby *last = moby + pool->count;
    int count = 0;

    do {
        if ((moby->flags & 1) == 0) {
            count++;
        }
        moby++;
    } while (moby != last);
    return count;
}

static __inline__ unsigned char IsNear(Obj *o, Vec3 *pos, float radius)
{
    Row *row = &o->cls->rows[o->idx];

    if (row->shape != 0) {
        return func_01F118(radius, pos, row->shape->items, row->shape->count, o);
    }
    return func_111788(radius, pos, row->box, o);
}

void func_1A2A20(Obj *o)
{
    Setup *setup;
    State *data;
    Obj *held;
    Obj *source;
    Vec3 point;
    int spare;
    Setup *level;

    setup = o->setup;
    data = o->data;
    if (o->state == 0) {
        if (data->source->state == 0x25) {
            func_07C468(o, 1);
        }
        if (func_084588(setup->volume, func_01A0E0()) == 0) {
            o->timer += 0.033333335f;
            if (o->timer >= setup->delay) {
                o->step = 0;
                o->state = 1;
            }
        }
    } else if (o->state == 1) {
        if (o->step == 0) {
            o->timer = 0.0f;
            AddScaled(&point, &o->pos, &o->up, 4.0f);
            func_0754F8(data, D_00221720, &point, o, o);
            o->step = 1;
        } else if (o->step == 1) {
            o->timer += 0.033333335f;
            if (o->timer >= 1.0f) {
                o->step = 2;
                AddScaled(&point, &o->pos, &o->up, 10.0f);
                func_075700(D_00221700, o, 1, &D_00230D88, &point);
                o->timer = 0.0f;
            }
        } else if (o->step == 2) {
            o->timer += 0.033333335f;
            if (o->timer >= D_00221708.delay) {
                level = data->source->setup;
                spare = CountFree(D_003B2028);
                if (data->count == 0 || data->count % D_0023F288[level->level] != 0 || spare == 0) {
                    data->held = Create(0x78F48A6C, 0xCF56D20A, o, 0xFF);
                } else {
                    data->held = Create(0x4A5B389E, 0x4A5B389E, o, 0xFF);
                }
                data->count++;
                func_0756A0(data);
                o->step = 3;
            }
        } else {
            held = data->held;
            if (held != 0) {
                if (data->source != 0) {
                    source = data->source;
                    if (IsNear(held, &source->pos, 4.0f)) {
                        held->cls->hit(held, 0, 3, &source->pos, &source->forward, source, 1.0f);
                    }
                    if (held != 0 && (held->flags & 6) != 0) {
                        o->timer = 0.0f;
                        o->state = 0;
                        data->held = 0;
                    }
                }
            }
        }
    }
}
