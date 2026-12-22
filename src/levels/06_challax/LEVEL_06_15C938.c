/* RAC5 role
 * Symbol: func_15C938
 * Name: SeparateMovers
 * Kind: descriptive
 * Subsystem: Physics / Mover collisions
 * Confidence: high
 * Behavior: Separates two overlapping movers given by their indices, their
 *   last displacements and the sum of their radii. It normalises both
 *   displacements in the horizontal plane, takes the direction from the first
 *   to the second (or the front of the first when they stand on one spot) and
 *   moves them apart: only the one that has a collision volume when the other
 *   has none, otherwise each by half of the overlap. Each moved body is
 *   checked with func_02ED10 and its moved callback is called. When both were
 *   moved, the push direction is added to the average of every body that moved
 *   towards the other; when neither did, the choice depends on which
 *   displacement is not aligned with an axis.
 * Evidence: The caller LEVEL_01:0x16D468 passes the displacements since the
 *   last stored positions and the summed radii. func_15E408 is the running
 *   average of a two-component sample, and func_02ED10 takes the collision
 *   volume and the new position. The purpose of the near-zero tests on the
 *   displacement components is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x15C938; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x15C938 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;
typedef struct Volume Volume;

typedef struct {
    char pad00[0x28];
    void (*moved)(Actor *actor);
} Methods;

typedef struct {
    char pad00[0x10];
    Methods *methods;
} Class;

struct Actor {
    char pad00[0x20];
    Vec4 front;
    Vec4 pos;
    Class *class;
};

typedef struct {
    Actor *actor;
    Volume *volume;
} Body;

typedef struct {
    Body *body;
    char pad04[0x1C];
} Contact;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_02ED10(Volume *volume, Vec4 *pos, int flag);
extern void func_15E408(Contact *contact, float x, float z);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv;

        len = Sqrt(len);
        inv = 1.0f / len;
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline float SetFlatLength(Vec4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static inline int IsZero(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static inline void AddFlat(Vec4 *v, const Vec4 *delta, float amount)
{
    v->x += delta->x * amount;
    v->z += delta->z * amount;
}

static inline void Moved(Actor *actor)
{
    void (*moved)(Actor *actor) = actor->class->methods->moved;

    if (moved != 0)
        moved(actor);
}

static inline void Push(Body *body, Actor *actor, const Vec4 *delta, float amount)
{
    AddFlat(&actor->pos, delta, amount);
    func_02ED10(body->volume, &actor->pos, 1);
    Moved(actor);
}

void func_15C938(Contact *contacts, unsigned int first, unsigned int second, Vec4 *firstMove, Vec4 *secondMove, float overlap)
{
    Body *a = contacts[first].body;
    Body *b = contacts[second].body;
    Actor *actorA = a->actor;
    Actor *actorB = b->actor;
    int pending = 1;
    Vec4 delta;
    float distance;

    firstMove->y = 0.0f;
    secondMove->y = 0.0f;
    Normalize(firstMove);
    Normalize(secondMove);
    Sub(&delta, &actorB->pos, &actorA->pos);
    delta.y = 0.0f;
    distance = SetFlatLength(&delta, 1.0f);
    overlap -= distance;
    if (distance == 0.0f)
        Copy(&delta, &actorA->front);
    if (a->volume != 0 && b->volume == 0) {
        Push(a, actorA, &delta, -overlap);
    } else if (a->volume == 0 && b->volume != 0) {
        Push(b, actorB, &delta, overlap);
    } else {
        Push(a, actorA, &delta, overlap * -0.5f);
        Push(b, actorB, &delta, overlap * 0.5f);
        if (Dot(firstMove, &delta) > 0.0f) {
            pending = 0;
            func_15E408(&contacts[first], -delta.x, -delta.z);
        }
        if (Dot(secondMove, &delta) < 0.0f) {
            func_15E408(&contacts[second], delta.x, delta.z);
            pending = 0;
        }
        if (pending) {
            if (!(unsigned char)IsZero(firstMove->x) && !(unsigned char)IsZero(firstMove->z)) {
                func_15E408(&contacts[second], delta.x, delta.z);
            } else if (!(unsigned char)IsZero(secondMove->x) && !(unsigned char)IsZero(secondMove->z)) {
                func_15E408(&contacts[first], -delta.x, -delta.z);
            } else {
                func_15E408(&contacts[first], -delta.x, -delta.z);
                func_15E408(&contacts[second], delta.x, delta.z);
            }
        }
    }
}
