/* Tests the movement segment and submits an orientation on either the
   selected contact or the secondary hit path. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 direction;
    char pad10[0x20];
    Vec4 position;
    char pad40[0x18];
    struct MoveState *state;
} MoveObject;

struct MoveState {
    void *owner;
    void *ignore_first;
    void *ignore_second;
};

typedef struct {
    Vec4 normal;
    void *object;
    int kind;
} ProbeHit;

typedef struct {
    Vec4 right, up, forward, position;
} MoveBasis;

extern const Vec4 D_001CCD48;
extern int func_01EBF0(float, float *, ProbeHit *, const Vec4 *,
                       const Vec4 *, int, int, int);
extern int func_164C78(MoveObject *, Vec4 *, Vec4 *);
extern void func_165128(MoveObject *, const MoveBasis *);
extern float sqrtf(float);

static __inline__ void cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

static __inline__ void normalize(Vec4 *vector)
{
    float len_squared = vector->x * vector->x + vector->y * vector->y
                      + vector->z * vector->z;

    if (!(len_squared < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(len_squared);

        vector->x *= inverse;
        vector->y *= inverse;
        vector->z *= inverse;
    }
}

int func_165248(MoveObject *object, const Vec4 *first, const Vec4 *last, float length)
{
    Vec4 from = *first;
    Vec4 to = *last;
    Vec4 delta;
    MoveBasis basis;
    struct MoveState *state = object->state;
    ProbeHit hit;
    float distance;

    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    if (func_01EBF0(length, &distance, &hit, &from, &object->direction, 0x28, 0, 0) &&
        hit.kind == 2 && hit.object != state->ignore_first &&
        hit.object != state->ignore_second) {
        distance *= 0.85f;
        object->position.x = from.x + distance * delta.x;
        object->position.y = from.y + distance * delta.y;
        object->position.z = from.z + distance * delta.z;
        func_164C78(object, &from, &to);
        basis.position = object->position;
        basis.forward.x = hit.normal.x;
        basis.forward.y = hit.normal.y;
        basis.forward.z = hit.normal.z;
        cross(&basis.right, &D_001CCD48, &basis.forward);
        normalize(&basis.right);
        cross(&basis.up, &basis.forward, &basis.right);
    } else {
        if (func_164C78(object, &from, &to) == 0)
            return 0;
        basis.position = object->position;
        basis.forward.x = -object->direction.x;
        basis.forward.y = -object->direction.y;
        basis.forward.z = -object->direction.z;
        normalize(&basis.forward);
        cross(&basis.right, &D_001CCD48, &basis.forward);
        normalize(&basis.right);
        cross(&basis.up, &basis.forward, &basis.right);
    }
    func_165128(object, &basis);
    return 1;
}

/* USA LEVEL_16 links 1232 of 1268 bytes with gnu-ee-trial-divpad.
   308 differing words, first at +0x0.
   Verify the fallback return, the fourth lanes of the matrix bases and the
   packed query/transform bindings before retrying. */
