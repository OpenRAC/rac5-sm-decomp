/* RAC5 role
 * Symbol: func_18F7D0
 * Name: SteerAroundNeighbors
 * Kind: descriptive
 * Subsystem: AI navigation
 * Confidence: medium
 * Behavior: Aims a walking actor at the current point of its path, then
 *   looks at up to twelve neighbors of that path section. Every neighbor
 *   closer than 1.5 units on the way pushes the walk target aside, to the
 *   other side when the first choice is blocked or too close to an earlier
 *   neighbor. If the goal itself is occupied it stops walking and switches the
 *   actor to the mode given by func_18EFC0; the result tells whether any
 *   neighbor was avoided.
 * Evidence: func_0320E0 and func_031F80 receive the walker, a target point
 *   and the actor position; func_032848 tests a point against the walker
 *   flags. func_18EFC0 and func_18EBB0 pick and apply the next mode. The
 *   purpose of the walker flags byte at 0x2C is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18F7D0; one complete USA placement
 */

/* LEVEL_01.REL:0x18F7D0 */
typedef struct {
    float x;
    float z;
} Flat;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[4];
    Vec4 *points;
} Path;

typedef struct Actor Actor;

typedef struct {
    Actor *actor;
    char pad_04[0x18];
} Neighbor;

typedef struct {
    char pad_00[0x58];
    Neighbor *neighbors;
} Crowd;

typedef struct {
    Flat target;
    Flat goal;
    char pad_10[0x1C];
    unsigned char flags;
    char pad_2D[0x37];
    Crowd *crowds[11];
    Path *path;
} Walker;

typedef struct {
    char pad_000[0x4F8];
    unsigned char point;
    unsigned char pending;
    char pad_4FA[2];
    unsigned char walking;
} State;

struct Actor {
    char pad_00[0x30];
    Vec4 position;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0xE];
    Walker *walker;
    State *state;
};

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_031F80(Walker *walker, Vec4 *point, Vec4 *from);
extern void func_0320E0(Walker *walker, Vec4 *point, Vec4 *from);
extern int func_032848(Walker *walker, Vec4 *point, int flags);
extern void func_18EBB0(Actor *actor, unsigned char from, unsigned char to);
extern int func_18EFC0(Actor *actor);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline int IsZero(float x)
{
    return fabsf(x) <= 0.00001f;
}

static inline float LengthSquared(Flat *v)
{
    return v->x * v->x + v->z * v->z;
}

static inline float Length(Flat *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static inline float Dot(Flat *a, Flat *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline int SetLength(Flat *v, float length)
{
    float square = LengthSquared(v);

    if (square < 2.3841858e-07f)
        return 0;
    square = length / Sqrt(square);
    v->x = square * v->x;
    v->z = square * v->z;
    return 1;
}

static inline float DistanceSquared(Vec4 *a, Flat *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static inline float PointDistanceSquared(Vec4 *a, Vec4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static inline void Between(Flat *out, Vec4 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void Subtract(Flat *out, Flat *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void AddScaled(Flat *out, Vec4 *a, Flat *b, float k)
{
    out->x = a->x + b->x * k;
    out->z = a->z + b->z * k;
}

static inline void Aim(Flat *out, Walker *walker, Vec4 *from)
{
    out->x = walker->target.x - from->x;
    out->z = walker->target.z - from->z;
}

static inline void CopyPoint(Vec4 *out, Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static inline void AimAtPoint(Walker *walker, State *state, Actor *actor)
{
    Vec4 point;

    CopyPoint(&point, &walker->path->points[state->point]);
    func_0320E0(walker, &point, &actor->position);
}

static inline float Normalize(Flat *v)
{
    float length = Length(v);

    if (SetLength(v, 1.0f))
        return length;
    return 0.0f;
}

int func_18F7D0(Actor *actor)
{
    State *state = actor->state;
    Walker *walker = actor->walker;
    Crowd *crowd;
    Vec4 *visited[12];
    unsigned int count = 0;
    unsigned char i;
    int first;


    if (state->point >= 11)
        return 0;
    crowd = walker->crowds[state->point];
    if (crowd == 0)
        return 0;
    first = 1;
    AimAtPoint(walker, state, actor);
    {
        Flat heading;
        Flat offset;
        Flat plane;
        Flat normal;
        Vec4 proposed;
        Vec4 other_side;

        Aim(&heading, walker, &actor->position);
        Normalize(&heading);
        for (i = 0; i < 12; i++) {
            Neighbor *neighbor = &crowd->neighbors[i];
            Actor *other = neighbor->actor;
            float square;
            float distance;
            float along;
            unsigned int j;
            int next;

            if (other == 0)
                continue;
            Between(&offset, &other->position, &actor->position);
            square = LengthSquared(&offset);
            if (square >= 2.25f)
                continue;
            along = Dot(&offset, &heading) / Sqrt(square);
            if ((unsigned char)IsZero(along))
                continue;
            if (first && DistanceSquared(&other->position, &walker->goal) < 2.25f) {
                state->pending = 0;
                state->walking = 0;
                next = func_18EFC0(actor);
                func_18EBB0(actor, actor->mode, next);
                return 0;
            }
            first = 0;
            visited[count++] = &other->position;
            AddScaled(&plane, &actor->position, &heading, along);
            Subtract(&normal, &plane, &other->position);
            distance = Length(&normal);
            proposed.x = plane.x;
            proposed.z = plane.z;
            proposed.y = 0.0f;
            proposed.w = 1.0f;
            if ((unsigned char)IsZero(distance)) {
                normal.x = heading.z;
                normal.z = -heading.x;
                proposed.x += normal.x * 1.5f;
                proposed.z += normal.z * 1.5f;
            } else {
                float k = 1.0f / distance;

                normal.x *= k;
                normal.z *= k;
                proposed.x += normal.x * (1.5f - distance);
                proposed.z += normal.z * (1.5f - distance);
            }
            if (!func_032848(walker, &proposed, walker->flags)) {
                other_side.x = plane.x + normal.x * -1.5f;
                other_side.z = plane.z + normal.z * -1.5f;
                if (func_032848(walker, &other_side, walker->flags)) {
                    proposed.x = other_side.x;
                    proposed.z = other_side.z;
                }
            } else {
                for (j = 0; j < count - 1; j++) {
                    if (PointDistanceSquared(visited[j], &proposed) < 2.25f) {
                        other_side.x = plane.x + normal.x * -1.5f;
                        other_side.z = plane.z + normal.z * -1.5f;
                        if (func_032848(walker, &other_side, walker->flags)) {
                            proposed.x = other_side.x;
                            proposed.z = other_side.z;
                        }
                        break;
                    }
                }
            }
            func_031F80(walker, &proposed, &actor->position);
            Aim(&heading, walker, &actor->position);
            SetLength(&heading, 1.0f);
        }
        return count != 0;
    }
}
