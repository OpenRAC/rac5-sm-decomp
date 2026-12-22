/* RAC5 role
 * Symbol: func_1A3BB8
 * Name: Level02TriggeredDoor_update
 * Kind: descriptive
 * Subsystem: Level logic / Doors
 * Confidence: high
 * Behavior: Per-frame update of a door that opens when enough triggers are
 *   active. State 0 waits until the active count reaches the needed count,
 *   state 1 moves the door down by 3.46 units and marks it open in the level
 *   data, state 2 moves it back up unless the point returned by func_01AC80 is
 *   within half a unit of the door plane, and state 3 waits until the count
 *   drops below the needed value. Each move refreshes the pooled bounding box.
 *   Returns nothing.
 * Evidence: The function is the update slot of the class
 *   Level02TriggeredDoor; the movement writes the y position at 0x34,
 *   func_1A40B0 and func_1A4110 start and stop the moving sound, func_028F20
 *   and func_028F80 add and remove an entry of a four-slot table, and
 *   func_088610 and func_09BC40 refresh the box. The byte written at 0x6B0
 *   plus the door index is taken to be the open flag.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A3BB8; one complete USA placement
 */

/* LEVEL_02.REL:0x1A3BB8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct {
    char pad00[0xC];
    int hidden;
    int blended;
    int shiny;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[0x58];
    char *data;
} Level;

typedef struct {
    float height;
    float amount;
    Level *level;
    char pad0C[4];
    unsigned char door;
    unsigned char needed;
} Data;

typedef struct Reg Reg;
struct Reg {
    Reg *next;
    char pad04[0xB];
    unsigned char pool;
    Obj *owner;
    Reg **prev;
};

typedef struct {
    char pad00[0x68];
} Pool;

struct Obj {
    char pad00[0x20];
    Vec4 normal;
    Vec4 pos;
    Model *model;
    unsigned char part;
    unsigned char state;
    char pad46[0xE];
    Data *data;
    Reg *reg;
    void *trigger;
    char pad60[4];
    unsigned int flags;
    char pad68[8];
    float active;
};

extern Pool D_00246BF8[];

extern float fabsf(float x);
extern void func_1A40B0(Obj *o);
extern void func_1A4110(Obj *o);
extern void func_028F20(void *trigger);
extern void func_028F80(void *trigger);
extern void func_01AC80(Vec4 *out);
extern int func_088610(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_09BC40(Pool *pool, Reg *reg, Vec4 *lo, Vec4 *hi, unsigned int flags);

static inline void Unlink(Reg *n)
{
    if (n->prev != 0) {
        *n->prev = n->next;
        if (n->next != 0)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static inline int GetBounds(Reg *reg, Vec4 *lo, Vec4 *hi)
{
    return func_088610(lo, hi, reg->owner);
}

static inline void RefreshBounds(Obj *o, Reg *reg)
{
    Vec4 lo;
    Vec4 hi;
    Model *model = o->model;
    Part *part = &model->parts[o->part];
    unsigned int base = o->flags & 0x1420;
    unsigned int flags = base | 1;

    if (part->hidden != 0)
        flags = base | 0x81;
    if (part->blended != 0)
        flags |= 0x100;
    if (part->shiny != 0)
        flags |= 0x200;
    if (model->kind == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    if (GetBounds(reg, &lo, &hi) != 0) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        Vec4 *first;
        int big;
        int pool;

        if (dx > 8.0f || dz > 8.0f)
            big = 1;
        else
            big = 0;
        first = &lo;
        pool = big;
        Unlink(reg);
        reg->pool = big;
        func_09BC40(&D_00246BF8[pool], reg, first, &hi, flags);
    } else {
        Unlink(reg);
    }
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline int ToBool(unsigned char value)
{
    return value;
}

static inline int IsEqual(float a, float b)
{
    return ToBool(fabsf(a - b) <= 1e-5f);
}

static inline void Sub(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_1A3BB8(Obj *o)
{
    Data *data = o->data;
    Reg *reg = o->reg;
    int state = o->state;

    if (state == 0) {
        if (data->needed < o->active || IsEqual(data->needed, o->active)) {
            o->state = 1;
            func_1A40B0(o);
            data->amount = 0.0f;
            o->active = data->needed;
        }
    } else if (state == 1) {
        data->amount += 0.050000004f;
        if (data->amount >= 1.0f) {
            data->amount = 1.0f;
            o->state = 3;
            func_1A4110(o);
            if (data->level != 0)
                (data->level->data + data->door)[0x6B0] = 1;
            func_028F20(o->trigger);
        }
        o->pos.y = Lerp(data->height, data->height - 3.46f, data->amount);
        RefreshBounds(o, reg);
    } else if (state == 2) {
        Vec4 hero;
        Vec4 offset;

        func_01AC80(&hero);
        Sub(&offset, &hero, &o->pos);
        if (fabsf(Dot(&offset, &o->normal)) < 0.5f) {
            o->state = 1;
            return;
        }
        data->amount -= 0.050000004f;
        if (data->amount <= 0.0f) {
            data->amount = 0.0f;
            o->state = 0;
            func_1A4110(o);
            func_028F80(o->trigger);
        }
        o->pos.y = Lerp(data->height, data->height - 3.46f, data->amount);
        RefreshBounds(o, reg);
    } else if (state == 3) {
        if (o->active < data->needed) {
            o->state = 2;
            (data->level->data + data->door)[0x6B0] = 0;
            func_1A40B0(o);
        }
    }
}
