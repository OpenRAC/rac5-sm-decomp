/* RAC5 role
 * Symbol: func_1B14E0
 * Name: UpdateDamageBox
 * Kind: descriptive
 * Subsystem: Weapons / Damage volume
 * Confidence: high
 * Behavior: Checks one damage volume for a hit. It takes the two opposite
 *   corners of the object's box, collects up to ten targets along the line
 *   between them while the owner's collision shape is flagged as ignored, and
 *   calls the damage handler of the first target that has one, with a value
 *   from the difficulty table. Without such a target it tests the objects of
 *   the linked record in the same way. It returns 1 after a hit, when the
 *   running time has reached its limit or 45, or when any target was found,
 *   and 0 otherwise.
 * Evidence: The handler is the class callback at 0x20, called with element 1
 *   and hit class 1. func_027B98 selects the row of the table D_00222D90,
 *   whose block is chosen by D_00223780. The caller uses the result to remove
 *   the object. The class of the object is not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B14E0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B14E0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Target Target;
typedef struct Object Object;

typedef int (*Handler)(float damage, Target *target, int element, int hit_class, Vec3 *position, Vec3 *direction, Object *source);

typedef struct Class {
    char pad_00[0x20];
    Handler handler_20;
} Class;

struct Target {
    char pad_00[0x40];
    Class *class_40;
};

typedef struct CollisionTag {
    unsigned short index_00;
    unsigned char kind_02;
    unsigned char pool_03;
} CollisionTag;

typedef struct Shape {
    char pad_00[8];
    unsigned short flags_08;
    char pad_0A[6];
} Shape;

typedef struct Pool {
    char pad_00[0x64];
    Shape *shapes_64;
} Pool;

typedef struct Owner {
    char pad_00[0x58];
    CollisionTag *tag_58;
} Owner;

typedef struct Beam {
    char pad_00[8];
    void *world_08;
    Owner *owner_0C;
    float time_10;
    float duration_14;
} Beam;

struct Object {
    char pad_00[0x20];
    Vec3 extent_20;
    float pad_2C;
    Vec3 center_30;
    char pad_3C[0x18];
    Beam *beam_54;
};

typedef struct Tuning {
    char pad_00[0x20];
    float values_20[4][4][4];
} Tuning;

extern Pool D_00238AF8[];
extern const Vec3 D_00220E08;
extern Tuning D_00222D90;
extern int D_00223780;

extern float sqrtf(float x);
extern void *memset(void *destination, int value, unsigned int size);
extern int func_027B98(void);
extern unsigned int func_01C1C8(float length, Target **hits, int capacity, const Vec3 *start, const Vec3 *direction, int group, int filter, int mask, int slot);
extern Target *func_16C578(void *world, Owner *skip, const Vec3 *start, const Vec3 *end);

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Normalize(Vec3 *d, const Vec3 *s, const Vec3 *fallback)
{
    float square = s->x * s->x + s->y * s->y + s->z * s->z;
    float length;

    if (square < 2.3841858e-07f) {
        Copy(d, fallback);
        return 0.0f;
    }
    length = Sqrt(square);
    Scale(d, s, 1.0f / length);
    return length;
}

static inline float GetTuning(int column)
{
    return D_00222D90.values_20[D_00223780 - 1][func_027B98()][column];
}

static inline unsigned int FindTargets(Target **hits, int capacity, const Vec3 *start, const Vec3 *end)
{
    Vec3 delta;
    Vec3 direction;
    float length;

    Subtract(&delta, end, start);
    length = Normalize(&direction, &delta, &D_00220E08);
    return func_01C1C8(length, hits, capacity, start, &direction, 0x129, 0x101, 0x3E, 1);
}

int func_1B14E0(Object *object)
{
    Beam *beam = object->beam_54;
    Vec3 start;
    Vec3 end;
    Target *hits[10];
    unsigned int count;
    unsigned int i;
    Shape *shape;
    Target *target;
    Target *other;
    const Class *other_class;

    AddScaled(&start, &object->center_30, &object->extent_20, -0.5f);
    AddScaled(&end, &object->center_30, &object->extent_20, 0.5f);
    memset(hits, 0, sizeof(hits));
    if (beam->owner_0C != 0 && beam->owner_0C->tag_58->index_00 != 0xFFFF) {
        shape = &D_00238AF8[beam->owner_0C->tag_58->pool_03].shapes_64[beam->owner_0C->tag_58->index_00];
        shape->flags_08 |= 8;
    }
    count = FindTargets(hits, 10, &start, &end);
    if (beam->owner_0C != 0 && beam->owner_0C->tag_58->index_00 != 0xFFFF) {
        shape = &D_00238AF8[beam->owner_0C->tag_58->pool_03].shapes_64[beam->owner_0C->tag_58->index_00];
        shape->flags_08 &= ~8;
    }
    for (i = 0; i < count; i++) {
        target = hits[i];
        if (target != 0 && target->class_40->handler_20 != 0) {
            target->class_40->handler_20(GetTuning(1), target, 1, 1, &object->center_30, &object->extent_20, object);
            return 1;
        }
    }
    if (beam->world_08 != 0) {
        other = func_16C578(beam->world_08, beam->owner_0C, &start, &end);
        if (other != 0) {
            other_class = other->class_40;
            other_class->handler_20(GetTuning(1), other, 1, 1, &object->center_30, 0, object);
            return 1;
        }
    }
    if (beam->time_10 >= beam->duration_14)
        return 1;
    if (beam->time_10 >= 45.0f)
        return 1;
    return count != 0;
}
