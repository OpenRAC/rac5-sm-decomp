/* RAC5 role
 * Symbol: func_16CCA0
 * Name: HitObjectsOnPath
 * Kind: descriptive
 * Subsystem: Collision / Damage
 * Confidence: high
 * Behavior: Tests the path of an object from the point at offset 0x30 to the
 *   point at 0x10. It collects up to four objects on that line and calls the
 *   damage function of each class that has one, except the class with key
 *   0xC78F8181, with the start point, the direction, the object as attacker
 *   and an amount from a table indexed by level and by func_0285F0. If a
 *   target answers 4 the end point is moved to the point of the path closest
 *   to a fixed position.
 * Evidence: func_01D088 fills the hit list, the damage function is a member
 *   of the class record at offset 0x20, func_121D68 projects a point onto a
 *   line. The names of the event 1 and level 2 passed to the damage function
 *   and of the result 4 are not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x16CCA0; one complete USA placement
 */

/* LEVEL_07.REL:0x16CCA0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;
typedef struct Target Target;

typedef struct {
    char pad_00[0x20];
    int (*damage_20)(Target *target, int event, int level, Vec4 *from, Vec4 *dir, Obj *attacker, float amount);
    int key_24;
} Type;

struct Target {
    char pad_00[0x40];
    Type *type_40;
};

struct Obj {
    char pad_00[0x10];
    Vec3 end_10;
    char pad_1C[0x30 - 0x1C];
    Vec3 start_30;
};

extern Vec3 D_0022CB88;
extern float D_0022EB20[][4][4];
extern int D_0022F4F0;
extern Vec3 D_00250180;

extern float sqrtf(float x);
extern unsigned int func_01D088(Target **hits, int max, Vec3 *from, Vec3 *dir, float length, int a, int b, int c, int d);
extern int func_0285F0(void);
extern int func_121D68(Vec3 *out, Vec3 *a, Vec3 *b, Vec3 *p);

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Set4(Vec4 *d, float x, float y, float z, float w)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = w;
}

static __inline__ float Normalize(Vec3 *out, const Vec3 *in, const Vec3 *fallback)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float length;
    float scale;

    if (square < 2.3841858e-07f) {
        Set(out, fallback->x, fallback->y, fallback->z);
        return 0.0f;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    Set(out, scale * in->x, scale * in->y, scale * in->z);
    return length;
}

static __inline__ float GetStat(int row, int column)
{
    return D_0022EB20[D_0022F4F0 - 1][row][column];
}

static __inline__ int Damage(Target *target, int event, int level, const Vec3 *from, const Vec3 *dir, Obj *attacker, float amount)
{
    Type *type = target->type_40;
    Vec4 from4;
    Vec4 dir4;

    Set4(&from4, from->x, from->y, from->z, 1.0f);
    Set4(&dir4, dir->x, dir->y, dir->z, 0.0f);
    return type->damage_20(target, event, level, &from4, &dir4, attacker, amount);
}

void func_16CCA0(Obj *o)
{
    Target *hits[4] = { 0 };
    Vec3 delta;
    Vec3 dir;
    Vec3 *end = &o->end_10;
    Vec3 *start = &o->start_30;
    float length;
    float amount;
    unsigned int count;
    unsigned int i;

    Set(&delta, end->x - start->x, end->y - start->y, end->z - start->z);
    length = Normalize(&dir, &delta, &D_0022CB88);
    count = func_01D088(hits, 4, start, &dir, length, 0x129, 0x101, 0x2A, 1);
    for (i = 0; i < count; i++) {
        if (hits[i]->type_40->damage_20 != 0 && hits[i]->type_40->key_24 != 0xC78F8181) {
            amount = GetStat(func_0285F0(), 1);
            if (Damage(hits[i], 1, 2, start, &dir, o, amount) == 4)
                func_121D68(end, start, end, &D_00250180);
        }
    }
}
