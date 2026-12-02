/* USA LEVEL_04.REL:0x196110, 600 bytes. Advance the effect's angle in
 * state 1, update its transform and replace its active pool entry.
 * Pinned / gnu-ee-trial, -quiet -O2 -G0: 576 bytes, 143 differing
 * words, first at +0x00. Reopen with the matrix and pool callback
 * contracts and the exact live ranges of the two endpoint vectors.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x0C];
    int flag0C, flag10, flag14;
    char pad18[0x1C];
} ConfigEntry;

typedef struct {
    char pad00[4];
    ConfigEntry *entries;
    char pad08[0x37];
    unsigned char selector;
} Config;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Config *config;
    unsigned char index;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Owner *owner;
    Vec3 start;
    Vec3 end;
    unsigned char nextPool;
    char pad21;
    unsigned short extraFlags;
    Matrix transform;
    float angle;
} State;

typedef struct {
    float basis[12];
    Vec3 pos;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    State *effect;
    char pad5C[8];
    unsigned int flags;
} Obj;

typedef struct {
    char pad00[0x68];
} Pool;

extern Pool D_00249EF8[];
extern void func_027110(int, unsigned char, unsigned char);
extern void func_12FC58(Matrix *, float);
extern void func_1310E8(Obj *, Matrix *, Matrix *);
extern void func_098950(Pool *, unsigned int);
extern void func_098368(Pool *, State *, Vec3 *, Vec3 *, unsigned int);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void func_196110(Obj *obj)
{
    unsigned char state = obj->state;
    State *effect = obj->effect;
    Matrix rotation;
    Vec3 start, end;
    Owner *owner;
    ConfigEntry *entry;
    unsigned int flags;
    unsigned int base;
    unsigned char nextPool;

    if (state == 0) {
        if (obj->flags & 0x00200000u) {
            obj->flags |= 0x400;
            obj->state = 1;
            func_027110(0x9C, 1, 0xFF);
        }
        return;
    }
    if (state != 1) {
        return;
    }
    effect->angle += 0.011635529808700085f;
    if (effect->angle >= 2.094395160675049f) {
        effect->angle = 2.094395160675049f;
        obj->state = 2;
    }
    func_12FC58(&rotation, -effect->angle);
    func_1310E8(obj, &rotation, &effect->transform);
    obj->pos.x = effect->transform.m[12];
    obj->pos.y = effect->transform.m[13];
    obj->pos.z = effect->transform.m[14];
    owner = effect->owner;
    Add(&start, &effect->start, &owner->pos);
    Add(&end, &effect->end, &owner->pos);
    entry = &owner->config->entries[owner->index];
    base = owner->flags & 0x1420;
    flags = base | 0x81;
    if (entry->flag0C == 0)
        flags = base | 1;
    if (entry->flag10 != 0)
        flags |= 0x100;
    if (entry->flag14 != 0)
        flags |= 0x200;
    if (owner->config->selector == 1)
        flags |= 0x800;
    if ((owner->flags >> 3) & 1)
        flags |= 0x400;
    nextPool = effect->nextPool;
    flags |= effect->extraFlags;
    if (effect->handle != 0xFFFF) {
        func_098950(&D_00249EF8[effect->pool], effect->handle);
    }
    effect->handle = 0xFFFF;
    effect->pool = nextPool;
    func_098368(&D_00249EF8[nextPool], effect, &start, &end, flags);
}
