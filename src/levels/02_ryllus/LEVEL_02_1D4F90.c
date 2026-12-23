/* RAC5 role
 * Symbol: func_1D4F90
 * Name: StoneIdolStrike
 * Kind: descriptive
 * Subsystem: Actors / Stone idol
 * Confidence: high
 * Behavior: Update callback of a stone idol. In mode 11 it only spawns the
 *   debris pieces. In mode 9, while the animation time is between 0.167 and
 *   0.4, it takes the positions of joints 28 and 29, collects at most 16
 *   objects around their middle with half of their distance as radius, and
 *   deals one point of damage to each of them; the idol itself is left out of
 *   the search. When the object that holds the target slot of the idol is
 *   among them and has flag 8 set, the idol gives up its own slot in the base
 *   object and clears the target slot number. Returns nothing.
 * Evidence: StoneIdol::activate at LEVEL_02:0x1D3C20 installs this address
 *   as the update callback. func_040AF8 applies damage to the player and is
 *   used for objects with model kind 3, func_01CD48 collects objects around a
 *   point, func_083968 reads a joint position and func_1D5788 spawns the
 *   debris. func_167A78 releases a slot. The meaning of object flag 8 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D4F90; one complete USA placement
 */

/* LEVEL_02.REL:0x1D4F90 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Idol Idol;

typedef struct {
    char pad00[0x20];
    int (*hit)(Idol *object, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Idol *source, float damage);
    char pad24[0x1B];
    unsigned char kind;
} Model;

typedef struct {
    Idol *owner;
    char pad04[0xC];
} Slot;

typedef struct {
    Slot slots[8];
} Base;

typedef struct {
    char pad00[0x30];
    Idol *target;
    Idol *base;
    char pad38[0x10];
    unsigned char target_slot;
    unsigned char slot;
} Setup;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
} Proxy;

struct Idol {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    char pad44;
    unsigned char mode;
    char pad46[0xE];
    void *setup;
    Proxy *proxy;
    char pad5C[8];
    int flags;
};

extern int func_01CD48(void *out, int max, const Vec3 *position, int include, int exclude, int kinds, int shape, float radius);
extern int func_040AF8(float damage, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Idol *source);
extern float func_083378(Idol *o);
extern void func_083968(Idol *o, Vec3 *out, int joint);
extern void func_167A78(Idol *o, unsigned char index);
extern void func_1D5788(Idol *o);
extern float sqrtf(float x);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline int FindTargets(Idol *o, Idol **out, const Vec3 *center, float radius)
{
    Proxy *proxy = o->proxy;
    int count;

    proxy->flags |= 8;
    count = func_01CD48(out, 16, center, 0x129, 0x101, 0xAE3E, 1, radius);
    proxy->flags &= ~8;
    return count;
}

static inline void Hit(Idol *target, Idol *source, float damage)
{
    if (target->model->hit)
        target->model->hit(target, 2, 1, &source->position, 0, source, damage);
}

static inline void Strike(Idol *o, Setup *setup, Idol **targets, const Vec3 *center, float radius)
{
    unsigned int count = FindTargets(o, targets, center, radius);
    Idol *seated = ((Base *)setup->target->setup)->slots[setup->target_slot].owner;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Idol *target = targets[i];

        if (target->model->kind == 3) {
            func_040AF8(1.0f, 2, 1, &o->position, 0, o);
        } else {
            Hit(target, o, 1.0f);
            if (target == seated && (seated->flags & 8)) {
                func_167A78(setup->base, setup->slot);
                setup->target_slot = 0xFF;
            }
        }
    }
}

void func_1D4F90(Idol *o)
{
    if (o->mode == 11) {
        func_1D5788(o);
    } else if (o->mode == 9) {
        Setup *setup = o->setup;
        float time = func_083378(o);

        if (time >= 0.16666667f && time < 0.4f) {
            Vec3 left;
            Vec3 right;
            Vec3 across;
            Vec3 center;
            Idol *targets[16];
            float radius;

            func_083968(o, &left, 0x1C);
            func_083968(o, &right, 0x1D);
            Sub(&across, &right, &left);
            radius = Length(&across) * 0.5f;
            Add(&center, &left, &right);
            Scale(&center, 0.5f);
            Strike(o, setup, targets, &center, radius);
        }
    }
}
