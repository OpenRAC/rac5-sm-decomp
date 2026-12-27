/* RAC5 role
 * Symbol: func_167588
 * Name: FireArcWeapon
 * Kind: descriptive
 * Subsystem: Weapons / Arc
 * Confidence: medium
 * Behavior: Runs one step of an arc weapon. It collects the objects around
 *   the points of the arc, tests each one against every second point with a
 *   radius that shrinks along the arc, and sends damage of kind 65 plus the
 *   weapon level to at most 32 of them, with a second effect of kind 73 plus
 *   the level where that is possible. On every third call it also casts one
 *   branch in a slightly random direction and, where it hits, draws a short
 *   beam and a mark. It returns the hit distance, the stored range between
 *   those calls, or -1.
 * Evidence: func_0921F8 fills the list at D_00216F48, func_01E7A0 and
 *   func_10CA08 test the shapes, D_00202958 is the damage table and
 *   func_015F48 reports the result to the player. func_11D648 rotates a vector
 *   about an axis, func_0200D0 is the ray test and func_0DFDE8 creates the
 *   beam. The weapon behind slot 10 is not identified by name.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x1688D8
 */

/* LEVEL_09.REL:0x1688D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Object Object;

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    unsigned char count;
    char pad_01[3];
    int items;
} Shapes;

typedef struct {
    char pad_00[0x10];
    Shapes *shapes;
    int mesh;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x18];
    int (*hit)(Object *target, int element, int hit_class, Vec4 *position, Vec4 *direction, Object *source, float amount);
} Model;

typedef struct {
    char pad_000[0xF8];
    int slot;
    char pad_0FC[0x4A0];
    Object *self;
    char pad_5A0[0x448];
    unsigned char aiming;
    char pad_9E9[3];
    Vec3 aim_point;
    Vec3 aim_normal;
} Player;

typedef struct {
    Player *player;
    char pad_004[0x214];
    Vec3 points[8];
    float range;
} WeaponData;

struct Object {
    Matrix matrix;
    Model *model;
    unsigned char index;
    char pad_45[0x13];
    WeaponData *data;
};

typedef struct {
    int pad_00;
    Object *object;
} Entry;

typedef struct {
    char pad_00[0x68];
} Cell;

typedef struct {
    Object *object;
    int point;
} Hit;

typedef struct {
    Vec3 normal;
    char pad_0C[0x14];
} Contact;

typedef struct {
    char pad_00[0x3C];
    int level;
} WeaponSlot;

typedef struct Effect Effect;

struct Effect {
    void (*update)(Effect *effect);
    char pad_04[0x14];
    float life;
    char pad_1C[0x10];
    float full_life;
};

extern int D_001F14A4;
extern float D_001F13D8;
extern float D_001F13DC;
extern Vec4 D_00201A78;
extern DamageInfo D_00202958[];
extern unsigned int D_00209F44;
extern Cell D_00216E78[2];
extern Entry **D_00216F48;

extern int rand(void);
extern float sqrtf(float x);
extern int func_015F48(Player *player, int weapon, Object *object, int result);
extern int func_01E7A0(float radius, Vec3 *position, int items, int count, Object *object);
extern int func_0200D0(float *out, Contact *contact, Vec3 *origin, Vec3 *direction, float distance, int mask, int value, int reject);
extern WeaponSlot *func_023920(int weapon, int slot);
extern long func_070C58(Object *object);
extern void func_070E70(Object *object, int index, int weapon, Player *player, float value);
extern int func_0921F8(Entry **list, Cell *cell, Vec3 *low, Vec3 *high, int a, int b);
extern Effect *func_0DFDE8(int kind, Vec3 *start, Vec3 *end, Vec4 *velocity, float size, unsigned int color, unsigned int end_color, float life, int a, int b, int c, int d, int e, int f);
extern void func_0E6790(int kind, Vec3 *position, Vec3 *normal, float width, unsigned int color, float end, float start, float angle, int texture, Vec3 *side, int count, int flag);
extern int func_10CA08(float radius, Vec3 *position, int mesh, Object *object);
extern void func_114518(Vec3 *low, Vec3 *high, Vec3 *point, float radius);
extern void func_11D648(Vec3 *out, Vec3 *v, Vec3 *axis, float angle);
extern void func_167548(Effect *effect);

static inline float Random(void)
{
    return rand() * 4.656613e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline int RandomInt(int count)
{
    return rand() % count;
}

static inline float RandomSigned(float low, float high)
{
    float range = high - low;
    float value = range * Random();
    float sign = RandomInt(2) * 2.0f + -1.0f;

    return (low + value) * sign;
}

static inline void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Lower(Vec3 *out, Vec3 *v, float k)
{
    out->x = v->x - k;
    out->y = v->y - k;
    out->z = v->z - k;
}

static inline void Raise(Vec3 *out, Vec3 *v, float k)
{
    out->x = v->x + k;
    out->y = v->y + k;
    out->z = v->z + k;
}

static inline void Scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline Entry **Gather(Entry **list, Vec3 *low, Vec3 *high, int a, int b)
{
    unsigned int i;

    for (i = 0; i < 2; i++)
        list += func_0921F8(list, &D_00216E78[i], low, high, a, b);
    return list;
}

static inline int Count(Vec3 *low, Vec3 *high, int a, int b)
{
    return Gather(D_00216F48, low, high, a, b) - D_00216F48;
}

static inline float DamageAmount(DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->amount;
    case 2:
        return info->amount * 0.5f;
    default:
        return info->amount;
    }
}

static inline int Damage(Object *target, int index, Vec4 *position, Vec4 *direction, Object *source)
{
    DamageInfo *info;

    if (target->model->hit == 0)
        return -1;
    info = &D_00202958[index];
    return target->model->hit(target, info->element, info->hit_class, position, direction, source, DamageAmount(info));
}

static inline unsigned char Touches(Object *object, Vec3 *point, float radius)
{
    ModelEntry *entry = &object->model->entries[object->index];

    if (entry->shapes)
        return func_01E7A0(radius, point, entry->shapes->items, entry->shapes->count, object);
    return func_10CA08(radius, point, entry->mesh, object);
}

float func_167588(Object *object, Matrix *muzzle, int far)
{
    WeaponData *data = object->data;
    Vec3 low;
    Vec3 high;
    Hit hits[32];
    unsigned int count;
    unsigned int corner;
    int found;
    Entry **entry;
    Entry **end;

    Lower(&low, &data->points[0], 0.75f);
    Raise(&high, &data->points[0], 0.75f);
    for (corner = 2; corner < 8; corner += 2)
        func_114518(&low, &high, &data->points[corner], 0.75f);
    found = Count(&low, &high, 0x129, 0x101);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 10 of 575 words differ */
        entry = D_00216F48;
    } while (0);
    end = entry + found;
    count = 0;
    for (; entry != end; entry++) {
        Object *target = (*entry)->object;
        unsigned int i;

        if (target == data->player->self)
            continue;
        if (func_070C58(target) == 0 && target->model->hit == 0)
            continue;
        for (i = 0; i < 8; i += 2) {
            float radius = i * -0.35f * 0.125f + 0.75f;

            if (Touches(target, &data->points[i], radius)) {
                if (target->model->hit && count < 32) {
                    hits[count].object = target;
                    hits[count].point = i;
                    count++;
                }
                break;
            }
        }
    }
    {
        Hit *hit = hits;
        Hit *last = hits + count;

        for (; hit != last; hit++) {
            WeaponSlot *slot = func_023920(0xA, data->player->slot);
            Vec4 position;
            Vec4 direction;
            Vec4 *up;
            int result;

            Copy((Vec3 *)&position, &data->points[hit->point]);
            position.w = 1.0f;
            direction.w = 1.0f;
            up = &hit->object->matrix.up;
            direction.x = -up->x;
            direction.y = -up->y;
            direction.z = -up->z;
            result = Damage(hit->object, slot->level + 0x41, &position, &direction, object);
            func_015F48(object->data->player, 0xA, hit->object, result);
            if (func_070C58(hit->object) && result)
                func_070E70(hit->object, slot->level + 0x49, 0xA, object->data->player, 0.0f);
        }
    }
    D_001F14A4 = (D_001F14A4 + 1) % 3;
    if (D_001F14A4 != 0)
        return data->range;
    {
        Player *player = data->player;
        float length = far ? 12.0f : 3.0f;
        Vec3 side;
        Vec3 direction;
        Contact contact;
        float distance;
        float angle;
        int touched;

        angle = Random() * 6.2831855f;
        func_11D648(&side, (Vec3 *)&muzzle->up, (Vec3 *)&muzzle->forward, angle);
        angle = RandomSigned(-0.34906587f, 0.34906587f);
        func_11D648(&direction, (Vec3 *)&muzzle->forward, &side, angle);
        if (player->aiming) {
            Vec3 offset;

            Subtract(&offset, &player->aim_point, (Vec3 *)&muzzle->position);
            if (Dot(&offset, &direction) < 0.0f) {
                Copy((Vec3 *)&muzzle->position, &player->aim_point);
                distance = 0.01f;
            } else {
                distance = Length(&offset);
            }
            Copy(&contact.normal, &player->aim_normal);
            touched = 1;
        } else {
            touched = func_0200D0(&distance, &contact, (Vec3 *)&muzzle->position, &direction, length, 0x28, 0, 0);
        }
        if (touched) {
            Vec3 offset;
            Vec3 start;
            Vec3 bounce;
            Vec3 finish;
            float life;
            float glow;
            Effect *effect;

            distance *= 0.9f;
            Scale(&offset, (Vec3 *)&muzzle->forward, distance);
            Add(&start, (Vec3 *)&muzzle->position, &offset);
            Add(&bounce, &side, &contact.normal);
            Scale(&bounce, &bounce, 2.0f / Length(&bounce));
            Add(&finish, &start, &bounce);
            life = RandomRange(D_001F13D8, D_001F13DC);
            glow = (life - (5.0000997f / STEP)) * (1.0f / 25.0f) * 0.5f;
            effect = func_0DFDE8(0, &start, &finish, &D_00201A78, RandomRange(0.2f, 0.5f), D_00209F44,
                                 D_00209F44 & 0xFFFFFF, life, 1, 1, 3, 1, 0, 0);
            if (effect) {
                effect->update = func_167548;
                effect->full_life = effect->life * 2.0f;
            }
            func_0E6790(2, &start, &contact.normal, 0.2f, 0xFF4080FF, glow, glow * 0.9f, 0.0f, 0, &side, 3, 0);
            return distance;
        }
    }
    return -1.0f;
}
