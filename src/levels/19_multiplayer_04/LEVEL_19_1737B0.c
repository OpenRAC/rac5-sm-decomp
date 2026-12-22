/* RAC5 role
 * Symbol: func_1737B0
 * Name: ExplodeAndDamageNearbyEntities
 * Kind: inferred
 * Subsystem: Weapon / Explosion
 * Confidence: medium
 * Behavior: Triggers effect 7 at the object's position and an optional
 *   preset, then collects up to 32 entities within a range computed from the
 *   weapon size. For each entity that has a handler it computes the unit
 *   direction from the object and calls the handler with the two row values,
 *   the position, the direction and an amount that is multiplied by the global
 *   D_001E07B0 for row modes 1 and 2. Unless the row is 0xFB it credits the
 *   result to the owner with kind 10, and it calls func_065418 with row 0x52
 *   when func_065200 allows it.
 * Evidence: The table D_001CEE28 and the handler call are the same as in
 *   another function of this module that notifies nearby entities; func_015320
 *   updates the owner record. That the amount is damage is inferred from the
 *   direction and scale arguments.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1737B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1737B0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Entity Entity;

typedef struct {
    char pad_00[0x20];
    int (*fn)(Entity *self, int a, int b, Vec3 *at, Vec3 *direction, void *source, float amount);
} Handler;

struct Entity {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Handler *handler;
};

typedef struct {
    char *owner;
    char pad_04[0xC];
    float size;
    char pad_14[0x10];
    int row;
} Info;

typedef struct {
    int mode;
    float amount;
    int a;
    int b;
} Row;

typedef struct {
    char pad_00[0x14];
    float v[4];
} Preset;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x1C];
    Info *info;
} Object;

extern Row D_001CEE28[];
extern float D_001E07B0;

extern float sqrtf(float x);
extern void func_0D9350(unsigned int index, float *position);
extern Preset *func_0217D0(unsigned int index);
extern void func_073660(Object *o, Preset *p, int a, int b, int c, int d, int e, int f, float x, float y, float z, float w);
extern float func_173528(float value);
extern unsigned int func_01A758(Entity **out, int max, float *position, int a, int b, int c, int d, float range);
extern int func_015320(char *record, int kind, Entity *entity, int result);
extern long long func_065200(Object *o);
extern void func_065418(Object *o, int a, long long, long long, float);

static __inline__ void Copy3(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Sub3(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ float Amount(Row *row)
{
    float amount;

    switch (row->mode) {
    case 0:
        amount = row->amount;
        break;
    case 1:
    case 2:
        amount = D_001E07B0 * row->amount;
        break;
    default:
        amount = row->amount;
        break;
    }
    return amount;
}

static __inline__ int Notify(Entity *entity, int index, Vec3 *at, Vec3 *direction, void *source)
{
    Row *row;

    if (entity->handler->fn == 0)
        return -1;
    row = &D_001CEE28[index];
    return entity->handler->fn(entity, row->a, row->b, at, direction, source, Amount(row));
}

void func_1737B0(Object *o)
{
    Entity *list[32];
    Vec3 at;
    Vec3 direction;
    Preset *p;
    Info *info;
    Entity *entity;
    char *owner;
    unsigned int n;
    unsigned int i;
    int kind;
    int result;

    func_0D9350(7, &o->position.x);
    p = func_0217D0(3);
    if (p)
        func_073660(o, p, 0, 0, 0, 0, 0, 1, p->v[0], p->v[1], p->v[2], p->v[3]);
    info = o->info;
    n = func_01A758(list, 32, &o->position.x, 0x129, 0x101, 0x36, 1, func_173528(info->size));
    for (i = 0; i < n; i++) {
        entity = list[i];
        if (entity->handler->fn) {
            Copy3(&at, &entity->position);
            Sub3(&direction, &at, &o->position);
            Normalize(&direction);
            kind = 0;
            owner = 0;
            result = Notify(entity, info->row, &at, &direction, o);
            if (info->row != 0xFB) {
                kind = 10;
                owner = o->info->owner;
            }
            if (kind && owner)
                func_015320(owner, kind, entity, result);
            if (((int (*)(Object *o))func_065200)(o))
                ((void (*)(Object *o, int a, float x, int kind, int owner))func_065418)(o, 0x52, 0.0f, kind, (int)owner);
        }
    }
}
