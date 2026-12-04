/*
 * LEVEL_06.REL [0x198EA0, 0x199158).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 720 of 696 bytes with 167 differing words. First
 * difference +0x2C.
 * Reopen on active versus inactive flag scheduling and the saved-register layout around
 * the bounds test.
 */
typedef struct Actor Actor;

typedef struct {
    float x, y, z, w;
} Vector;

typedef struct {
    unsigned char reserved_00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    unsigned char reserved_18[0x1C];
} Part;

typedef struct {
    unsigned char reserved_00[4];
    Part *parts;
    unsigned char reserved_08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    unsigned short pool_slot;
    unsigned char reserved_02;
    unsigned char pool_index;
    Actor *owner;
    unsigned char reserved_08[0xE];
    unsigned char inhibit_timer;
    unsigned char reserved_17[0x22];
    unsigned char active;
} Work;

struct Actor {
    unsigned char reserved_00[0x40];
    Model *model;
    unsigned char part_index;
    unsigned char state;
    unsigned char reserved_46[0x12];
    Work *work;
    unsigned char reserved_5C[8];
    unsigned int flags;
};

typedef struct {
    unsigned char storage[0x68];
} Pool;

extern Pool D_0021C478[];
extern int func_07B530(void *, void *, void *);
extern void func_08E4A8(Pool *, unsigned int);
extern void func_08DEC0(Pool *, Work *, Vector *, Vector *, unsigned int);

static inline unsigned int pool_flags(const Actor *actor, unsigned int mask)
{
    const Part *part = &actor->model->parts[actor->part_index];
    unsigned int flags = (actor->flags & mask) | 0x11;

    if (part->field_0C != 0)
        flags |= 0x80;
    if (part->field_10 != 0)
        flags |= 0x100;
    if (part->field_14 != 0)
        flags |= 0x200;
    if (actor->model->kind == 1)
        flags |= 0x800;
    if (actor->flags & 8)
        flags |= 0x400;
    return flags;
}

static inline int pool_index(const Vector *lo, const Vector *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    return dx > 8.0f || dz > 8.0f;
}

void func_198EA0(Actor *actor)
{
    Work *work = actor->work;
    Vector lo, hi;
    unsigned int flags;
    int index;

    if (actor->state == 1)
        return;

    work->inhibit_timer = 0;
    actor->flags &= ~0x400u;
    if ((actor->flags & 7) != 1)
        return;

    if (work->active != 0) {
        flags = pool_flags(actor, 0x1020);
        if (func_07B530(&lo, &hi, work->owner)) {
            index = pool_index(&lo, &hi);
            if (work->pool_slot != 0xFFFF)
                func_08E4A8(&D_0021C478[work->pool_index], work->pool_slot);
            work->pool_slot = 0xFFFF;
            work->pool_index = index;
            func_08DEC0(&D_0021C478[index], work, &lo, &hi, flags);
        } else if (work->pool_slot != 0xFFFF) {
            func_08E4A8(&D_0021C478[work->pool_index], work->pool_slot);
            work->pool_slot = 0xFFFF;
        }
    } else {
        work->active = 1;
        flags = pool_flags(actor, 0x1420);
        if (func_07B530(&lo, &hi, work->owner)) {
            index = pool_index(&lo, &hi);
            work->pool_index = index;
            func_08DEC0(&D_0021C478[index], work, &lo, &hi, flags);
        }
    }
}
