/* RAC5 role
 * Symbol: func_16C990
 * Name: ResolveSpherePairs
 * Kind: descriptive
 * Subsystem: Collision / Sphere pairs
 * Confidence: medium
 * Behavior: Tests every pair of spheres in a list for overlap. Pairs with a
 *   member whose object has flag 4, or with the same center, are skipped. When
 *   the squared distance is below the square of the sum of the radii, the pair
 *   goes to func_16CBD8 if one of the two objects has flag 1, otherwise to
 *   func_16CE48 together with the moves of both bodies from their stored
 *   positions.
 * Evidence: The list has records of 44 bytes with an object, a stored
 *   position and a radius at 0x20. func_16CBD8 pushes two objects apart and
 *   func_16CE48 separates two entries of the same list; the caller
 *   LEVEL_02:0x16C088 passes the list and its count. What the two flags of the
 *   object mean is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16C990; one complete USA placement
 */

/* LEVEL_02.REL:0x16C990 */
typedef struct Body {
    char pad00[0x30];
    float pos[3];
} Body;

typedef struct Obj {
    Body *body;
    char pad04[0x14];
    unsigned char flags;
} Obj;

typedef struct Entry {
    Obj *obj;
    float pos[3];
    char pad10[0x10];
    float radius;
    char pad24[8];
} Entry;

extern float fabsf(float x);
extern void func_16CBD8(Obj *a, Obj *b, float *v, float r, float R);
extern void func_16CE48(Entry *entries, unsigned int first, unsigned int second, float *firstDirection,
                        float *secondDirection, float separation);

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ float LengthSq3(const float *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

static __inline__ int IsZero(float x, float eps)
{
    return fabsf(x) <= eps;
}

static __inline__ int IsDisabled(Obj *const *object)
{
    return (*object)->flags & 4;
}

static __inline__ int IsPassive(Obj *const *object)
{
    return (*object)->flags & 1;
}

void func_16C990(Entry *list, unsigned int count)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < count; i++) {
        Obj *a = list[i].obj;

        if (IsDisabled(&a))
            continue;
        for (j = i + 1; j < count; j++) {
            Obj *b = list[j].obj;
            Body *bodyA;
            Body *bodyB;
            float delta[4];
            float first[4];
            float second[4];
            float distance;
            float reach;

            if (IsDisabled(&b))
                continue;
            bodyA = a->body;
            bodyB = b->body;
            Sub3(delta, bodyB->pos, bodyA->pos);
            reach = list[i].radius + list[j].radius;
            distance = LengthSq3(delta);
            if (!(distance < reach * reach))
                continue;
            if ((unsigned char)IsZero(distance, 1.0e-5f))
                continue;
            Sub3(first, bodyA->pos, list[i].pos);
            Sub3(second, bodyB->pos, list[j].pos);
            if (IsPassive(&list[i].obj) || IsPassive(&list[j].obj))
                func_16CBD8(a, b, delta, distance, reach);
            else
                func_16CE48(list, i, j, first, second, reach);
        }
    }
}
