/* RAC5 role
 * Symbol: func_151B90
 * Name: FireArcWeapon
 * Kind: descriptive
 * Subsystem: Weapons / Arc
 * Confidence: medium
 * Behavior: Runs one frame of an arc weapon. It collects the objects around
 *   the points of the arc, tests each one against every second point with a
 *   radius that shrinks along the arc, and sends damage of kind 65 plus the
 *   weapon level to at most 32 of them, with a second effect of kind 73 plus
 *   the level where that is possible. On every third call it also casts one
 *   branch in a slightly random direction and, where it hits, draws a short
 *   beam and a mark. It returns the hit distance, the stored length between
 *   those calls, or -1.
 * Evidence: func_085FD0 fills the list at D_001DE848, func_01CAE8 and
 *   func_0F2A68 test the shapes, D_001CF1A8 is the damage table and
 *   func_014C70 reports the result to the player. func_102300 rotates a vector
 *   about an axis, func_01E238 is the ray test and func_0D1A20 creates the
 *   beam. The weapon behind slot 10 is not identified by name.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x152E90
 */

/* LEVEL_18.REL:0x152E90 */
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
    unsigned char count;
    void *shapes;
} Hull;

typedef struct {
    char pad00[0x10];
    Hull *hull;
    void *box;
    char pad18[0x1C];
} Part;

typedef struct {
    int unk00;
    Part *parts;
    char pad08[0x18];
    int (*damage)(Object *target, int element, int hit_class, const Vec4 *from, const Vec4 *way, Object *source, float amount);
} Class;

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad000[0xF8];
    int gadget;
    char pad0FC[0x4A0];
    Object *body;
    char pad5A0[0x448];
    unsigned char aiming;
    Vec3 aim_point;
    Vec3 aim_normal;
} Player;

typedef struct {
    Player *player;
    char pad004[0x214];
    Vec3 points[8];
    float length;
} State;

struct Object {
    Matrix matrix;
    Class *class;
    unsigned char part;
    char pad45[0x13];
    State *state;
};

typedef struct {
    int unk00;
    Object *object;
} Entry;

typedef struct {
    char pad00[0x68];
} Region;

typedef struct {
    Object *object;
    int point;
} Struck;

typedef struct {
    char pad00[0x3C];
    int level;
} Gadget;

typedef struct {
    Vec4 normal;
    Object *object;
    int kind;
    char pad18[8];
} Contact;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[0x14];
    float width_start;
    char pad1C[0x10];
    float width_end;
} Beam;

extern Entry **D_001DE848;
extern Region D_001DE778[2];
extern const DamageInfo D_001CF1A8[];
extern float D_001E09B0;
extern int D_001BF094;
extern float D_001BEFC8;
extern float D_001BEFCC;
extern Vec4 D_001CE2B8;
extern unsigned int D_001D52AC;

extern int rand(void);
extern float sqrtf(float x);
extern int func_014C70(Player *player, int kind, Object *object, int result);
extern int func_01CAE8(const Vec3 *point, float radius, void *shapes, int count, Object *object);
extern int func_01E238(float *output, Contact *contact, const Vec4 *origin, const Vec4 *direction, float distance,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern Gadget *func_021710(int category, int selector);
extern long func_064860(Object *o);
extern void func_064A78(Object *o, int kind, float x, int slot, Player *player);
extern int func_085FD0(Entry **out, Region *region, const Vec3 *min, const Vec3 *max, int a, int b);
extern Beam *func_0D1A20(unsigned char group, const Vec4 *from, const Vec4 *to, const Vec4 *drift, unsigned int color_a, unsigned int color_b,
                         float width, float life, unsigned char fade_a, unsigned char fade_b, int count, int kind, unsigned char flag,
                         unsigned char first);
extern void func_0D6E98(int kind, const Vec4 *a, const Vec4 *b, float width, unsigned int color, float end, float start, float angle, int texture,
                        const Vec4 *c, int x, int flag);
extern int func_0F2A68(const Vec3 *point, float radius, void *box, Object *object);
extern void func_0F9ED0(Vec3 *min, Vec3 *max, const Vec3 *point, float radius);
extern void func_102300(Vec4 *out, const Vec4 *v, const Vec4 *axis, float angle);
extern void func_151B50(Beam *beam);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float Random(float min, float max)
{
    float range = max - min;

    return min + range * Random01();
}

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

static __inline__ float RandomSign(void)
{
    return (float)RandomIndex(2) * 2.0f + -1.0f;
}

static __inline__ float RandomTilt(float min, float max)
{
    float range = max - min;
    float value = Random01() * range;

    return (value + min) * RandomSign();
}

static __inline__ void AddTo(Vec3 *o, const Vec3 *a, float k)
{
    o->x = a->x + k;
    o->y = a->y + k;
    o->z = a->z + k;
}

static __inline__ void SubFrom(Vec3 *o, const Vec3 *a, float k)
{
    o->x = a->x - k;
    o->y = a->y - k;
    o->z = a->z - k;
}

static __inline__ void Negate(Vec4 *o, const Vec4 *a)
{
    o->x = -a->x;
    o->y = -a->y;
    o->z = -a->z;
}

static __inline__ void Copy(Vec4 *o, const Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static __inline__ void Add(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *o, const Vec3 *a, const Vec4 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Scale(Vec4 *o, float k, const Vec4 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Amount(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
        return info->amount;
    case 1:
    case 2:
        return D_001E09B0 * info->amount;
    default:
        return info->amount;
    }
}

static __inline__ int Damage(Object *target, int kind, const Vec4 *from, const Vec4 *way, Object *source)
{
    const DamageInfo *info;

    if (target->class->damage == 0)
        return -1;
    info = &D_001CF1A8[kind];
    return target->class->damage(target, info->element, info->hit_class, from, way, source, Amount(info));
}

static __inline__ unsigned char Touches(Object *o, const Vec3 *point, float radius)
{
    Part *part = &o->class->parts[o->part];

    if (part->hull != 0)
        return func_01CAE8(point, radius, part->hull->shapes, part->hull->count, o);
    return func_0F2A68(point, radius, part->box, o);
}

static __inline__ int Collect(const Vec3 *min, const Vec3 *max)
{
    Entry **next = D_001DE848;
    unsigned int i;

    for (i = 0; i < 2; i++)
        next += func_085FD0(next, &D_001DE778[i], min, max, 0x129, 0x101);
    return next - D_001DE848;
}

float func_151B90(Object *o, Matrix *matrix, int strong)
{
    State *state = o->state;
    Vec3 min;
    Vec3 max;
    Struck struck[32];
    Entry **entry;
    Entry **end;
    int total;
    Struck *hit;
    Struck *last;
    unsigned int count;
    unsigned int i;
    unsigned int j;

    SubFrom(&min, &state->points[0], 0.75f);
    AddTo(&max, &state->points[0], 0.75f);
    for (j = 2; j < 8; j += 2)
        func_0F9ED0(&min, &max, &state->points[j], 0.75f);
    total = Collect(&min, &max);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 10 of 573 words differ */
        entry = D_001DE848;
    } while (0);
    end = entry + total;
    count = 0;
    for (; entry != end; entry++) {
        Object *object = (*entry)->object;

        if (object == state->player->body)
            continue;
        if (!func_064860(object) && object->class->damage == 0)
            continue;
        for (i = 0; i < 8; i += 2) {
            float radius = (float)i * -0.35f * 0.125f + 0.75f;

            if (Touches(object, &state->points[i], radius)) {
                if (object->class->damage != 0 && count < 32) {
                    struck[count].object = object;
                    struck[count].point = i;
                    count++;
                }
                break;
            }
        }
    }
    for (hit = struck, last = hit + count; hit != last; hit++) {
        Gadget *gadget = func_021710(10, state->player->gadget);

        {
            Vec4 from;
            Vec4 way;
            int result;

            Copy(&from, &state->points[hit->point]);
            from.w = 1.0f;
            way.w = 1.0f;
            Negate(&way, &hit->object->matrix.up);
            result = Damage(hit->object, gadget->level + 0x41, &from, &way, o);
            func_014C70(o->state->player, 10, hit->object, result);
            if (func_064860(hit->object) && result != 0)
                func_064A78(hit->object, gadget->level + 0x49, 0.0f, 10, o->state->player);
        }
    }
    D_001BF094 = (D_001BF094 + 1) % 3;
    if (D_001BF094 != 0)
        return state->length;
    {
        Player *player = state->player;
        float range = strong ? 12.0f : 6.0f;
        Vec4 side;
        Vec4 direction;
        Contact contact;
        float distance;
        float angle;
        float turn;
        int found;

        turn = Random01() * 6.2831855f;
        func_102300(&side, &matrix->up, &matrix->forward, turn);
        angle = RandomTilt(-0.34906587f, 0.34906587f);
        func_102300(&direction, &matrix->forward, &side, angle);
        if (player->aiming) {
            Vec4 delta;

            Sub(&delta, &player->aim_point, &matrix->position);
            if (Dot(&delta, &direction) < 0.0f) {
                Copy(&matrix->position, &player->aim_point);
                distance = 0.01f;
            } else {
                distance = Length(&delta);
            }
            Copy(&contact.normal, &player->aim_normal);
            found = 1;
        } else {
            found = func_01E238(&distance, &contact, &matrix->position, &direction, range, 0x28, 0, 0);
        }
        if (found) {
            Vec4 step;
            Vec4 start;
            Vec4 bounce;
            Vec4 stop;
            float life;
            float width;
            Beam *beam;

            distance *= 0.9f;
            Scale(&step, distance, &matrix->forward);
            Add(&start, &matrix->position, &step);
            Add(&bounce, &side, &contact.normal);
            Scale(&bounce, 2.0f / Sqrt(Dot(&bounce, &bounce)), &bounce);
            Add(&stop, &start, &bounce);
            life = Random(D_001BEFC8, D_001BEFCC);
            width = (life - (5.0000997f / STEP)) * (1.0f / 25.0f) * 0.5f;
            beam = func_0D1A20(0, &start, &stop, &D_001CE2B8, D_001D52AC, D_001D52AC & 0xFFFFFF, Random(0.2f, 0.5f), life, 1, 1, 3, 1, 0, 0);
            if (beam != 0) {
                beam->update = func_151B50;
                beam->width_end = beam->width_start * 2.0f;
            }
            func_0D6E98(2, &start, &contact.normal, 0.2f, 0xFF4080FF, width, width * 0.9f, 0.0f, 0, &side, 3, 0);
            return distance;
        }
    }
    return -1.0f;
}
