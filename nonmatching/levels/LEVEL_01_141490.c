/* USA LEVEL_01:141490 under pinned / gnu-ee-trial (-quiet -O2 -G0).
 * 508 of 508 bytes with no difference in Pokitaru. Further placements
 * require qualified local bindings for the four called routines.
 * Reopen when the strict resolver can verify each call role independently.
 */

/* Agent Lasers update. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    Vec3 position;
} LaserUnit;

typedef struct {
    char pad_00[0xC];
    float speed;
    LaserUnit *units[5];
} LaserState;

typedef struct {
    char pad_00[0x20];
    Vec3 axis;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0x58 - 0x46];
    LaserState *laser;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Obj;

extern void func_141C40(Obj *obj);
extern void func_141B80(Obj *obj);
extern void func_141690(Obj *obj);
extern int func_141748(Obj *obj);

static __inline__ void scale(Vec3 *out, const Vec3 *in, float factor)
{
    out->x = factor * in->x;
    out->y = factor * in->y;
    out->z = factor * in->z;
}

static __inline__ void add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_141490(Obj *obj, float step)
{
    LaserState *laser = obj->laser;
    Vec3 motion;
    Vec3 position;
    Vec3 increment;
    unsigned int i;

    if ((obj->flags & 1) == 0)
        return;
    if (obj->state == 1) {
        func_141C40(obj);
        return;
    }

    obj->timer += step;
    if (obj->timer >= 5.0f) {
        func_141B80(obj);
        return;
    }

    scale(&motion, &obj->axis, laser->speed * step);
    add(&obj->position, &obj->position, &motion);
    func_141690(obj);

    scale(&position, &obj->axis, -0.375f);
    add(&position, &obj->position, &position);
    scale(&increment, &obj->axis, 0.15f);
    for (i = 0; i < 5; ++i) {
        copy(&laser->units[i]->position, &position);
        add(&position, &position, &increment);
    }

    if (func_141748(obj) != 0)
        func_141B80(obj);
}
