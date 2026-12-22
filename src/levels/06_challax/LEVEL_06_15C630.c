/* RAC5 role
 * Symbol: func_15C630
 * Name: PushObjectsApart
 * Kind: descriptive
 * Subsystem: Object movement
 * Confidence: medium
 * Behavior: Resizes a push vector so that two objects end up at the given
 *   radius, using the facing direction of the first object when they are
 *   almost at the same place. The object farther from its home point is moved
 *   along the push if func_02EC38 accepts the new place; otherwise the other
 *   object is moved the opposite way under the same check. After a move the
 *   handler at +0x28 of the class record of the nearer object is called,
 *   whichever of the two was moved.
 * Evidence: func_02EC38 is the accepted check that accepts or refuses a
 *   place for a record. Each home point holds two floats that are compared
 *   with the x and z of the object position at +0x30. That the call is meant
 *   for the nearer object in both cases is only what the body does.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x15C630; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x15C630 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct Object Object;

typedef struct {
    char pad_00[0x28];
    void (*moved)(Object *object);
} Handlers;

typedef struct {
    char pad_00[0x10];
    Handlers *handlers;
} Class;

struct Object {
    char pad_00[0x20];
    Vec4 direction;
    Vec4 position;
    Class *type;
};

typedef struct {
    Object *object;
    Vec2 *home;
} Body;

extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern int func_02EC38(Vec2 *home, Vec4 *position, int check, float radius);

static __inline__ void Clear(void *p, unsigned int n)
{
    memset(p, 0, n);
}

static __inline__ void Set2(Vec2 *v, float x, float z)
{
    v->x = x;
    v->z = z;
}

static __inline__ float Length2(const Vec2 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Moved(Object *object)
{
    if (object->type->handlers->moved != 0) {
        object->type->handlers->moved(object);
    }
}

static __inline__ void SetScaled(Vec2 *out, const Vec4 *direction, float s)
{
    out->x = s * direction->x;
    out->z = s * direction->z;
}

void func_15C630(Body *a, Body *b, Vec2 *push, float distance2, float radius)
{
    Vec2 toA;
    Vec2 toB;
    Vec2 step;
    Vec4 place;
    Body *first;
    Body *second;
    float lengthA;
    float lengthB;
    float length;
    float scale;

    Clear(&toA, sizeof(toA));
    toA.x = a->home->x - a->object->position.x;
    toA.z = a->home->z - a->object->position.z;
    lengthA = Length2(&toA);
    Clear(&toB, sizeof(toB));
    toB.x = b->home->x - b->object->position.x;
    toB.z = b->home->z - b->object->position.z;
    lengthB = Length2(&toB);
    if (distance2 > 9.99999974737875163555e-06f) {
        length = sqrtf(distance2);
        scale = (radius - length) / length;
        push->x *= scale;
        push->z *= scale;
    } else {
        SetScaled(push, &a->object->direction, radius);
    }
    if (lengthA < lengthB) {
        first = a;
        second = b;
        Set2(&step, push->x, push->z);
    } else {
        first = b;
        second = a;
        Set2(&step, -push->x, -push->z);
    }
    Copy4(&place, &second->object->position);
    place.x += step.x;
    place.z += step.z;
    if (!func_02EC38(second->home, &place, 1, 0.75f)) {
        Copy4(&place, &first->object->position);
        place.x -= step.x;
        place.z -= step.z;
        if (func_02EC38(first->home, &place, 1, 0.75f)) {
            Copy4(&first->object->position, &place);
            Moved(first->object);
        }
    } else {
        Copy4(&second->object->position, &place);
        Moved(first->object);
    }
}
