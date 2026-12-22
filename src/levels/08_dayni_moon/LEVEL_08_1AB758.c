/* RAC5 role
 * Symbol: func_1AB758
 * Name: ActivateCutscene01
 * Kind: descriptive
 * Subsystem: Cutscenes / Setup
 * Confidence: high
 * Behavior: Marks the object with flag 0x20 and turns the eight stored
 *   offsets of its setup into object pointers, failing with 0 when one is
 *   empty or points to an object without a class. It then copies the start
 *   object's transform into the work record, stores one sixtieth of the way to
 *   the end object's position as the step per frame, starts motion 7, clears
 *   the frame counter, installs func_1AC008 as callback and returns 1.
 * Evidence: It is the activate callback of class Level08Cutscene01; offsets
 *   are added to the level base D_0024FC54 and func_084B98 starts a motion by
 *   index. The purpose of the references other than start and end is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AB758; one complete USA placement
 */

/* LEVEL_08.REL:0x1AB758 */
typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[12];
    Vec3 position;
    float w;
} Matrix;

typedef union {
    unsigned int offset;
    Object *object;
} Reference;

typedef struct {
    Reference root;
    Reference first;
    Reference second;
    Reference third;
    Reference start;
    Reference end;
    Reference sixth;
    Reference seventh;
} Setup;

typedef struct {
    Matrix transform;
    Vec3 step;
    int frame;
} Work;

typedef struct {
    char pad_00[0xDC];
    void (*callback)(Object *object);
} Links;

struct Object {
    Matrix transform;
    void *class_data;
    char pad_44[4];
    Links *links;
    char pad_4C[8];
    Setup *setup;
    Work *work;
    char pad_5C[8];
    unsigned int flags;
};

extern char *D_0024FC54;

extern float func_084B98(Object *object, unsigned int motion);
extern void func_1AC008(Object *object);

static __inline__ int Resolve(Reference *reference)
{
    if (reference->offset == 0)
        return 0;
    reference->object = (Object *)(D_0024FC54 + reference->offset);
    return 1;
}

static __inline__ int ResolveActive(Reference *reference)
{
    Object *object;

    if (reference->offset == 0)
        return 0;
    object = (Object *)(D_0024FC54 + reference->offset);
    if (object->class_data == 0) {
        reference->object = 0;
        return 0;
    }
    reference->object = object;
    return 1;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

int func_1AB758(Object *object)
{
    Setup *setup = object->setup;
    Work *work;

    object->flags |= 0x20;
    if (!Resolve(&setup->root))
        return 0;
    if (!ResolveActive(&setup->first))
        return 0;
    if (!ResolveActive(&setup->second))
        return 0;
    if (!ResolveActive(&setup->third))
        return 0;
    if (!ResolveActive(&setup->start))
        return 0;
    if (!ResolveActive(&setup->end))
        return 0;
    if (!ResolveActive(&setup->sixth))
        return 0;
    if (!ResolveActive(&setup->seventh))
        return 0;
    work = object->work;
    work->transform = setup->start.object->transform;
    Subtract(&work->step, &setup->end.object->transform.position, &work->transform.position);
    Scale(&work->step, 0.016666668f);
    func_084B98(object, 7);
    work->frame = 0;
    object->links->callback = func_1AC008;
    return 1;
}
