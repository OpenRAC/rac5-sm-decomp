/* RAC5 role
 * Symbol: func_1D5CA0
 * Name: HitFirstObjectBehindAttack
 * Kind: descriptive
 * Subsystem: Weapons / Damage
 * Confidence: high
 * Behavior: Traces from a given point to the middle of an attack (its
 *   position plus half of its direction) and calls the damage callback of the
 *   first traced object whose class has one, with the amount of the current
 *   level from D_00232D00; the result is the result of that callback. Returns
 *   -1 when the attack is not enabled. Without a hit it returns 4 while the
 *   time is not above the limit and -1 afterwards.
 * Evidence: func_01C730 collects up to 10 objects from the shared node list
 *   and the class callback at 0x20 gets kind, amount, position and direction.
 *   The table row is selected by D_002336F0 minus one and func_028170. The
 *   names of the two return values 4 and -1 are not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D5CA0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1D5CA0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[4];
    int enabled_04;
    char pad_08[4];
    float timer_0C;
    float limit_10;
} Attack;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[0x18];
    Attack *attack_54;
} Actor;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*damage_20)(Object *o, int kind, float amount, int flag, Vec3 *pos, Vec3 *dir, Actor *from);
} Class;

struct Object {
    char pad_00[0x40];
    Class *class_40;
};

typedef struct {
    float first_00[2][4];
    float second_20[2][4];
} Amounts;

extern Amounts D_00232D00[];
extern int D_002336F0;
extern Vec3 D_00230D88;

extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern int func_028170(void);
extern int func_01C730(float length, Object **out, int max, Vec3 *from, Vec3 *dir, int mask, int filter, int groups, int slot);

static __inline__ void Mad(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ float Unit(Vec3 *out, const Vec3 *v, float squared)
{
    float length = sqrtf(squared);
    float inverse = 1.0f / length;

    out->x = inverse * v->x;
    out->y = inverse * v->y;
    out->z = inverse * v->z;
    return length;
}

static __inline__ float Normalize(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length < 2.3841858e-07f) {
        Copy(out, fallback);
        length = 0.0f;
    } else {
        length = Unit(out, v, length);
    }
    return length;
}

static __inline__ float Amount(int column)
{
    return D_00232D00[D_002336F0 - 1].second_20[func_028170()][column];
}

static __inline__ unsigned int CollectBetween(Object **list, int max, Vec3 *from, const Vec3 *to)
{
    Vec3 step;
    Vec3 dir;
    float length;

    Sub(&step, to, from);
    length = Normalize(&dir, &step, &D_00230D88);
    return func_01C730(length, list, max, from, &dir, 0x129, 0x101, 0x3E, 1);
}

int func_1D5CA0(Actor *self, Vec3 *target)
{
    Attack *attack = self->attack_54;
    Vec3 start;
    Object *list[10];
    unsigned int count;
    unsigned int i;

    if (attack->enabled_04 == 0) {
        return -1;
    }
    Mad(&start, &self->pos_30, &self->dir_20, 0.5f);
    memset(list, 0, sizeof(list));
    count = CollectBetween(list, 10, target, &start);
    for (i = 0; i < count; i++) {
        Object *o = list[i];
        if (o != 0 && o->class_40->damage_20 != 0) {
            return o->class_40->damage_20(o, 1, Amount(1), 1, &self->pos_30, &self->dir_20, self);
        }
    }
    if (attack->limit_10 >= attack->timer_0C) {
        return 4;
    }
    return -1;
}
